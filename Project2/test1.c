#include<stdio.h>
#include<stdlib.h>
#include<math.h>

// Define constants for array indices and magic numbers
#define IP_BYTES 4
#define PARAMS_COUNT 4
#define MIN_DISTANCE_INIT -1
#define ARGC_FILE_ONLY 2
#define ARGC_WITH_PARAMS 7

typedef struct { // struct for flow
    int flow_id;
    unsigned char src_ip[IP_BYTES]; // store IP as 4 bytes
    unsigned char dest_ip[IP_BYTES]; // store IP as 4 bytes
    int total_bytes;
    float flow_duration;
    int packet_count;
    float avg_int_arr_time;
}Flow;

typedef struct { // struct for cluster
    Flow *flows;
    int count;
}Cluster;

// Read flows from file into allocated memory
Flow *read_flows(FILE *file, int flowsSize) {
    // Allocate memory for all flows
    Flow *flows = malloc(flowsSize * sizeof(Flow));

    if(flows == NULL) { // memory allocation error handling
        perror("Failed to allocate memory for flows");
        exit(EXIT_FAILURE);
    }

    // Read each flow from the file
    for(int i = 0; i < flowsSize; i++) {
        Flow temp;
        // Parse flow data: id, src_ip, dest_ip, bytes, duration, packets, interarrival_time
        int result = fscanf(file,
                            "%d %hhu.%hhu.%hhu.%hhu %hhu.%hhu.%hhu.%hhu %d %f %d %f",
                            &temp.flow_id,
                            &temp.src_ip[0], &temp.src_ip[1],
                            &temp.src_ip[2], &temp.src_ip[3],
                            &temp.dest_ip[0], &temp.dest_ip[1],
                            &temp.dest_ip[2], &temp.dest_ip[3],
                            &temp.total_bytes,
                            &temp.flow_duration,
                            &temp.packet_count,
                            &temp.avg_int_arr_time);
        if (result == EOF) {
            break;
        }
        // Store parsed flow in array
        flows[i] = temp;
    }
    return flows;
}

// Calculate weighted Euclidean distance between two clusters
float calculate_distance(Cluster *a, Cluster *b, float params[PARAMS_COUNT]) {
    // Return invalid distance if cluster is empty
    if(a->count == 0 || b->count == 0) {
        return MIN_DISTANCE_INIT;
    }
    float avr_distance = 0;
    // Iterate through all flows in cluster a
    for(int i = 0; i < a->count; i++) {
        float a_avr_dist = 0;
        // Iterate through all flows in cluster b
        for(int j = 0; j < b->count; j++) {
            // Calculate differences for weighted distance
            int byte_diff = a->flows[i].total_bytes - 
                            b->flows[j].total_bytes;
            float time_diff = a->flows[i].flow_duration -
                              b->flows[j].flow_duration;
            float avg_t_diff = a->flows[i].avg_int_arr_time -
                               b->flows[j].avg_int_arr_time;

            // Calculate average packet length difference
            float avg_packet_length_a = (float)a->flows[i].total_bytes /
                                       a->flows[i].packet_count;
            float avg_packet_length_b = (float)b->flows[j].total_bytes /
                                       b->flows[j].packet_count;
            float avg_packet_length_diff = avg_packet_length_a -
                                         avg_packet_length_b;
            // Compute weighted Euclidean distance
            float result = sqrtf((params[0] * byte_diff * byte_diff) +
                         (params[1] * time_diff * time_diff) +
                         (params[2] * avg_t_diff * avg_t_diff) +
                         (params[3] * avg_packet_length_diff *
                          avg_packet_length_diff));
            a_avr_dist += result;
        }
        avr_distance += a_avr_dist / b->count;
    }   
    return avr_distance / a->count;
}

// Merge cluster b into cluster a and mark b as empty
void merge_clusters(Cluster *a, Cluster *b) {
    // Update cluster a count and allocate more memory
    a->count += b->count;
    a->flows = realloc(a->flows, (a->count) * sizeof(Flow));
    // Copy flows from cluster b to cluster a
    for(int i = 0; i < b->count; i++) {
        a->flows[a->count - b->count + i] = b->flows[i];
    }
    // Mark cluster b as empty
    b->count = 0;
    free(b->flows);
}

// Parse command line arguments and set parameters
int parse_arguments(int argc, char *argv[], int *N, float params[PARAMS_COUNT]) {
    // Check for valid argument count
    if(argc != ARGC_FILE_ONLY && argc != ARGC_WITH_PARAMS) {
        fprintf(stderr, "Usage: %s SOUBOR [N WB WT WD WS]\n", argv[0]);
        return 0;
    }
    // Parse weights if all parameters provided
    if (argc == ARGC_WITH_PARAMS) {
        *N = atoi(argv[2]);
        params[0] = atof(argv[3]);
        params[1] = atof(argv[4]);
        params[2] = atof(argv[5]);
        params[3] = atof(argv[6]);
    }
    return 1;
}

// Process hierarchical clustering until reaching N clusters
void perform_clustering(Cluster *clusters, int flowsSize, int N,
                       float distance_matrix[flowsSize][flowsSize],
                       float params[PARAMS_COUNT]) {
    // Initialize current cluster count
    int n = flowsSize;
    // Continue merging until reaching target N clusters
    while(n > N) {
        // Find the two closest clusters
        float min_distance = MIN_DISTANCE_INIT;
        int min_i = 0;
        int min_j = 0;
        // Search for minimum distance pair
        for(int i = 0; i < flowsSize; i++) {
            if(clusters[i].count == 0) {
                continue; // skip merged clusters
            }
            for(int j = i + 1; j < flowsSize; j++) {
                if(clusters[j].count == 0) {
                    continue; // skip merged clusters
                }
                // Check if this is new minimum
                if((distance_matrix[i][j] < min_distance ||
                    min_distance == MIN_DISTANCE_INIT) &&
                    distance_matrix[i][j] != MIN_DISTANCE_INIT) {
                    min_distance = distance_matrix[i][j];
                    min_i = i;
                    min_j = j;
                }
            }
        }

        // Check for errors in clustering process
        if(min_distance == MIN_DISTANCE_INIT) {
            fprintf(stderr, "No more clusters to merge.\n");
            break; // no more clusters to merge
        }
        if(clusters[min_i].count == 0 || clusters[min_j].count == 0) {
            fprintf(stderr,
                   "Error: One of the clusters to merge is merged.\n");
            break;
        }

        // Merge the two closest clusters
        merge_clusters(&clusters[min_i], &clusters[min_j]);

        // Recalculate distances after merge
        for(int k = 0; k < flowsSize; k++) {
            if(k != min_i) {
                // Recalculate distance for merged cluster
                distance_matrix[min_i][k] =
                    calculate_distance(&clusters[min_i], &clusters[k],
                                     params);
                distance_matrix[k][min_i] = distance_matrix[min_i][k];
            }
            // Invalidate distances for merged cluster
            distance_matrix[min_j][k] = MIN_DISTANCE_INIT;
            distance_matrix[k][min_j] = MIN_DISTANCE_INIT;
        }

        // Decrease number of active clusters
        n--;
    }
}

// Main entry point of the program
int main(int argc, char *argv[]) {
    // Validate input: must have at least filename
    if(argc < ARGC_FILE_ONLY) {
        fprintf(stderr, "Usage: %s SOUBOR [N WB WT WD WS]\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    int N;
    int flowsSize;
    FILE *file;
    // Initialize default weights
    float params[PARAMS_COUNT] = {1.0, 1.0, 1.0, 1.0};

    // Open file and read count of flows
    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }
    // Parse count from file header
    if(fscanf(file, "count=%d", &flowsSize) != 1) {
        fprintf(stderr, "Error reading count from file\n");
        fclose(file);
        return 1;
    }
    // Set initial N to total flows if not specified
    N = flowsSize;

    // Parse command line parameters if provided
    if(!parse_arguments(argc, argv, &N, params)) {
        fclose(file);
        return 1;
    }

    // Read all flows from file
    Flow *flows = read_flows(file, flowsSize);
    fclose(file);
    // Allocate memory for clusters
    Cluster *clusters = malloc(flowsSize * sizeof(Cluster));

    // Initialize each cluster with one flow
    for(int i = 0; i < flowsSize; i++) {
        clusters[i].flows = malloc(sizeof(Flow));
        clusters[i].flows[0] = flows[i];
        clusters[i].count = 1;
    }
    // Free original flows array, now in clusters
    free(flows);

    // Allocate distance matrix for all cluster pairs
    float distance_matrix[flowsSize][flowsSize] = ;
    // Fill distance matrix with initial distances
    for(int i = 0; i < flowsSize; i++) {
        distance_matrix[i][i] = MIN_DISTANCE_INIT;    // diagonal
        for(int j = i + 1; j < flowsSize; j++) {
            // Calculate distance between cluster i and j
            distance_matrix[i][j] =
                calculate_distance(&clusters[i], &clusters[j], params);
            // Mirror to lower triangle
            distance_matrix[j][i] = distance_matrix[i][j];
        }
    }

    // Perform hierarchical clustering
    perform_clustering(clusters, flowsSize, N, distance_matrix, params);

    // Print final clusters with their member flows
    printf("Clusters:\n");
    for(int i = 0; i < flowsSize; i++) {
        if(clusters[i].count == 0) {
            continue; // skip empty clusters
        }
        printf("cluster %d: ", i);
        // Print all flow ids in cluster
        for(int j = 0; j < clusters[i].count; j++) {
            printf("%d ", clusters[i].flows[j].flow_id);
        }
        printf("\n");
        // Free memory for cluster flows
        free(clusters[i].flows);
    }
    // Free clusters array
    free(clusters);
    return 0;
}