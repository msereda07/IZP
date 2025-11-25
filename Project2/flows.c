#include<stdio.h>
#include<stdlib.h>
#include<math.h>

// Define constants for array indices and parameters
#define IP_BYTES 4
#define PARAMS_COUNT 4

#define INVALID_DISTANCE -1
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

typedef struct {
    char *FileName;
    int N;
    float WB;
    float WT;
    float WD;
    float WS;
}Params;


enum MemoryAction {
    Allocate=0,
    Reallocate=1
};
void *ManageMemory(enum MemoryAction action, void *ptr, size_t size, const char *file, int line) {
    void *new_ptr;
    if(action == Allocate){
        new_ptr = malloc(size);
    }else{
        if(ptr == NULL){
            fprintf(stderr, "\n---MEMORY REALLOCATION FOR NULL POINTER---\n");
            fprintf(stderr, "   File: %s, Line: %d\n", file, line);
            fprintf(stderr, "   Note: Reallocation called with NULL pointer\n");
        }
        new_ptr = realloc(ptr, size); // realloc with NULL is equivalent to malloc
    }
    if(new_ptr == NULL) {
        fprintf(stderr, "\n---MEMORY %s ERROR---\n",
                action == Allocate ? "ALLOCATION" : "REALLOCATION");
        fprintf(stderr, "   File: %s, Line: %d\n", file, line);
        fprintf(stderr, "   Size requested: %zu bytes\n", size);
        fprintf(stderr, "   Failed to %s memory\n\n", action == Allocate ? "allocate" : "reallocate");
        exit(EXIT_FAILURE);
    }
    return new_ptr;
}

#define ALLOCATE(size) ManageMemory(Allocate, NULL, size, __FILE__, __LINE__)
#define REALLOCATE(var, size) ManageMemory(Reallocate, var ,size, __FILE__, __LINE__)

void UsageError(char *fileName, char *msg){
    fprintf(stderr, "Wrong Usage\n
        Usage: %s SOUBOR [N WB WT WD WS]\n
        %s \n",fileName, msg);
    exit(1);
}





// Read flows from file into allocated memory
Flow *readFlows(FILE *file, int flowsSize) { 
    Flow *flows = ALLOCATE(flowsSize * sizeof(Flow));// allocate memory for flows

    // Read each flow from file
    for(int i = 0; i < flowsSize; i++) {
        Flow temp;
        // Define IP index constants for parsing
        #define IP_INDEX_0 0
        #define IP_INDEX_1 1
        #define IP_INDEX_2 2
        #define IP_INDEX_3 3

        // Parse flow data: id, src_ip, dest_ip, bytes, duration, packets, interarrival_time
        int result = fscanf(file,
                           "%d %hhu.%hhu.%hhu.%hhu %hhu.%hhu.%hhu.%hhu %d %f %d %f",
                            &temp.flow_id,
                            &temp.src_ip[IP_INDEX_0], 
                            &temp.src_ip[IP_INDEX_1], 
                            &temp.src_ip[IP_INDEX_2], 
                            &temp.src_ip[IP_INDEX_3],
                            &temp.dest_ip[IP_INDEX_0], 
                            &temp.dest_ip[IP_INDEX_1], 
                            &temp.dest_ip[IP_INDEX_2], 
                            &temp.dest_ip[IP_INDEX_3],
                            &temp.total_bytes,
                            &temp.flow_duration,
                            &temp.packet_count,
                            &temp.avg_int_arr_time);
        if (result == EOF) { //exit on EOF
            fprintf(stderr, "Unexpected end of file while reading flows\n");
            break;
        }
        flows[i] = temp;// Store parsed flow in array
    }
    return flows;
}

// Create initial clusters with one flow each
Cluster *createClusters(Flow *flows, int flowsSize) {
    Cluster *clusters = ALLOCATE(flowsSize * sizeof(Cluster));// allocate memory for clusters

    // Initialize clusters (1 cluster = 1 flow)
    for(int i = 0; i < flowsSize; i++) {
        clusters[i].flows = ALLOCATE(sizeof(Flow));// allocate memory for flows in cluster
        clusters[i].flows[0] = flows[i];
        clusters[i].count = 1;
    }
    return clusters;
}

//Free all memory allocated for clusters
void freeClusters(Cluster *clusters, int flowsSize) {
    if(clusters != NULL) {
        for(int i = 0; i < flowsSize; i++) {
            if(clusters[i].flows != NULL) {
                free(clusters[i].flows);
                clusters[i].flows = NULL;
            }
        }
        free(clusters);
        clusters = NULL;
    }
}

// Calculate weighted Euclidean distance between two clusters
float calculateDistance(Cluster *a, Cluster *b,
                        Params *parsedParams) {
    // Return invalid if cluster is empty
    if(a->count == 0 || b->count == 0) {
        return INVALID_DISTANCE;
    }

    // Iterate through all flows in cluster a
    float avr_distance = 0;
    for(int i = 0; i < a->count; i++) {
        // Iterate through all flows in cluster b
        float a_avr_dist = 0;
        for(int j = 0; j < b->count; j++) {
            int byte_diff = a->flows[i].total_bytes -
                           b->flows[j].total_bytes;
            
            float time_diff = a->flows[i].flow_duration -
                             b->flows[j].flow_duration;
            // Calculate interarrival time difference
            float avg_t_diff = a->flows[i].avg_int_arr_time -
                              b->flows[j].avg_int_arr_time;
            // Calculate difference in average packet lengths
            float avg_packet_length_diff = 
                a->flows[i].total_bytes / a->flows[i].packet_count -
                b->flows[j].total_bytes / b->flows[j].packet_count;
            // Compute weighted Euclidean distance
            float result = sqrtf((parsedParams->WB * 
                            byte_diff * byte_diff) +
                         (parsedParams->WT * 
                            time_diff * time_diff) +
                         (parsedParams->WD * 
                            avg_t_diff * avg_t_diff) +
                         (parsedParams->WS * 
                            avg_packet_length_diff * avg_packet_length_diff));
            a_avr_dist += result;
        }
        //caculate average distance from a flow to all B flows
        avr_distance += a_avr_dist / b->count; 
    }
    //calculate average distance from all A flows to all B flows
    return avr_distance / a->count; 
}

// Create and fill distance matrix for all cluster pairs
float **createDistanceMatrix(Cluster *clusters, int flowsSize,
                            Params *parsedParams) {
    // Allocate memory for distance matrix
    float **distance_matrix = ALLOCATE(flowsSize * sizeof(float *));
    for(int i = 0; i < flowsSize; i++) { 
        distance_matrix[i] = ALLOCATE(flowsSize * sizeof(float));
    }

    // Now fill the matrix after all allocations are done
    for(int i = 0; i < flowsSize; i++) {
        // Set distance to self to invalid distance
        distance_matrix[i][i] = INVALID_DISTANCE;
        for(int j = i + 1; j < flowsSize; j++) {
            // Fill upper triangle with calculated distances
            distance_matrix[i][j] =
                calculateDistance(&clusters[i], &clusters[j], parsedParams);
            // Mirror to lower triangle
            distance_matrix[j][i] = distance_matrix[i][j];
        }
    }
    return distance_matrix;
}
float **recalculateDistances4Cluster(Cluster *clusters, int flowsSize,
                            int *min_posID,
                            float **distance_matrix,
                            Params *parsedParams) {
    // Recalculate entire distance matrix
    for(int i = 0; i < flowsSize; i++) {// recalculate distances
        if(i != min_posID[0]) {
            distance_matrix[min_posID[0]][i] = calculateDistance(&clusters[min_posID[0]], &clusters[i], parsedParams);
            distance_matrix[i][min_posID[0]] = distance_matrix[min_posID[0]][i];
        }
        distance_matrix[min_posID[1]][i] = -1; 
        distance_matrix[i][min_posID[1]] = -1;
    }
    // for(int i = 0; i < flowsSize; i++) {
    //     distance_matrix[i][i] = INVALID_DISTANCE; // diagonal
    //     for(int j = i + 1; j < flowsSize; j++) {
    //         distance_matrix[i][j] =
    //             calculateDistance(&clusters[i], &clusters[j], parsedParams);
    //         // Mirror to lower triangle
    //         distance_matrix[j][i] = distance_matrix[i][j];
    //     }
    // }
    return distance_matrix;
}
void printDistanceMatrix(float **distance_matrix, int flowsSize) {
    printf("Distance Matrix:\n");
    for(int i = 0; i < flowsSize; i++) {
        for(int j = 0; j < flowsSize; j++) {
            if(distance_matrix[i][j] == INVALID_DISTANCE) {
                printf("INF ");
            } else {
                printf("%.2f ", distance_matrix[i][j]);
            }
        }
        printf("\n");
    }
}

// Free all memory allocated for distance matrix
void freeDistanceMatrix(float **distance_matrix, int flowsSize) {
    // Free each row of the matrix
    if(distance_matrix != NULL) {
        for(int i = 0; i < flowsSize; i++) {
            if(distance_matrix[i] != NULL) {
                free(distance_matrix[i]);
                distance_matrix[i] = NULL;
            }
        }
        // Free the array of pointers
        free(distance_matrix);
        distance_matrix = NULL;
    }
}

// Find the two nearest clusters and return their indices
int *findNearestClustersIDs(Cluster *clusters, int flowsSize,
                        float **distance_matrix) {
    // Allocate array for two indices
    float min_distance = INVALID_DISTANCE;
    int *min_pos = ALLOCATE(2 * sizeof(int));
    // Initialize positions to zero
    min_pos[0] = 0;
    min_pos[1] = 0;
    // Search for minimum distance pair
    for(int i = 0; i < flowsSize; i++) {
        if(clusters[i].count == 0) {
            continue; // skip merged clusters
        }
        for(int j = i + 1; j < flowsSize; j++) {
            if(clusters[j].count == 0) {
                continue; // skip merged clusters
            }
            // Check if this is new minimum distance
            if((distance_matrix[i][j] < min_distance ||
                min_distance == INVALID_DISTANCE) &&
                distance_matrix[i][j] != INVALID_DISTANCE) {
                min_distance = distance_matrix[i][j];
                min_pos[0] = i;
                min_pos[1] = j;
            }
        }
    }
    return min_pos;
}

// Merge cluster b into cluster a and mark b as empty
void mergeClusters(Cluster *a, Cluster *b) {
    a->count += b->count;// Update cluster a count

    // Reallocate memory for merged flows
    a->flows = REALLOCATE(a->flows, (a->count) * sizeof(Flow));
    
    for(int i = 0; i < b->count; i++) {// Copy flows from cluster b to cluster a
        a->flows[a->count - b->count + i] = b->flows[i];
    }
    
    b->count = 0; // Mark cluster b as empty
    free(b->flows);
    b->flows = NULL; 
}

// Sort flows in cluster by flow_id using bubble sort
void sortFlowsInCluster(Cluster *cluster) {
    // Bubble sort for flows in cluster
    for(int i = 0; i < cluster->count - 1; i++) {
        for(int j = 0; j < cluster->count - i - 1; j++) {
            // Compare flow ids and swap if needed
            if(cluster->flows[j].flow_id >
               cluster->flows[j + 1].flow_id) {
                Flow temp = cluster->flows[j];
                cluster->flows[j] =
                    cluster->flows[j + 1];
                cluster->flows[j + 1] = temp;
            }
        }
    }
}

// Sort individual clusters by first flow_id using bubble sort 
void sortClusters(Cluster *clusters, int flowsSize) {
    // Bubble sort for clusters
    for(int i = 0; i < flowsSize - 1; i++) {
        for(int j = 0; j < flowsSize - i - 1; j++) {
            // Compare first flow ids in clusters
            if(clusters[j].flows[0].flow_id >
               clusters[j + 1].flows[0].flow_id) {
                Cluster temp = clusters[j];
                clusters[j] = clusters[j + 1];
                clusters[j + 1] = temp;
            }
        }
    }
}
Params *handleArgs(int argc, char *argv[]) {
    char *fileName = argv[0];
    if(argc < ARGC_FILE_ONLY) 
        UsageError(fileName, "");
    
    Params *params = ALLOCATE(sizeof(Params));
    // Set default values
    params->FileName = NULL;
    params->N = -1;
    params->WB = 1.0;
    params->WT = 1.0;
    params->WD = 1.0;
    params->WS = 1.0;
    
    params->FileName = argv[1];
    if(argc > ARGC_FILE_ONLY && argc < ARGC_WITH_PARAMS) 
        UsageError(fileName, "Not enough parameters.\n");
    
    if(argc == ARGC_WITH_PARAMS) {

        #define PARAMS_N_INDEX 2
        params->N = atoi(argv[PARAMS_N_INDEX]);
        if(params->N <= 0) {
            UsageError(fileName, "N must be a positive integer\n");
        }
        float *weights[] = {&params->WB, &params->WT, &params->WD, &params->WS};
        for(int i = 0; i < PARAMS_COUNT; i++) {
            *weights[i] = atof(argv[PARAMS_N_INDEX + 1 + i]);
        }
    }
    return params;
}
void printClustersWithSortedFlows(Cluster *clusters, int flowsSize) {
    printf("Clusters:\n");
    int cluster_index = 0;
    // Print all clusters with member flows
    for(int i = 0; i < flowsSize; i++) {
        if(clusters[i].count == 0) {
            continue; // skip empty clusters
        }
        printf("cluster %d: ", cluster_index++);
        // Sort flows in cluster if multiple flows
        if(clusters[i].count > 1) {
            sortFlowsInCluster(&clusters[i]);
        }
        // Print all flow ids in cluster
        for(int j = 0; j < clusters[i].count; j++) {
            printf("%d ", clusters[i].flows[j].flow_id);
        }
        printf("\n");
    }
}

void performClustering(Cluster *clusters, int flowsSize, 
                        float **distance_matrix, Params *parsedParams) {
    int n = flowsSize;
    while(n > parsedParams->N) {
        // printDistanceMatrix(distance_matrix, flowsSize);
        int *min_pos = findNearestClustersIDs(clusters, flowsSize, distance_matrix);
        mergeClusters(&clusters[min_pos[0]], &clusters[min_pos[1]]);
        recalculateDistances4Cluster(clusters, flowsSize, min_pos, distance_matrix, parsedParams);
        free(min_pos);
        n--;
    }
}

int main(int argc, char *argv[]) {
    // char *filename;
    Params *parsedParams = handleArgs(argc, argv);

    int flowsSize;
    FILE *file = fopen(parsedParams->FileName, "r");

    if (file == NULL) { // file opening error handling
        perror("Error opening file");
        return 1;
    }
    if(fscanf(file, "count=%d", &flowsSize) != 1 ||
       flowsSize <= 0) {
        fprintf(stderr, "Error reading count from file\n");
        fclose(file);
        return 1;
    }
    // Set initial N to total flows
    if(parsedParams->N == -1) parsedParams->N = flowsSize;

    Flow *flows = readFlows(file, flowsSize);

    fclose(file);

    // Create initial clusters
    Cluster *clusters = createClusters(flows, flowsSize);
    // Flows are now in clusters so free original array
    free(flows);

    // Create distance matrix for clustering
    float **distance_matrix = createDistanceMatrix(clusters, flowsSize,
                                                  parsedParams);

    performClustering(clusters, flowsSize, distance_matrix, 
                                                  parsedParams);
    
    // Sort clusters if all flows separate
    if(parsedParams->N == flowsSize) {
        sortClusters(clusters, flowsSize);
    }
    // Print results
    printClustersWithSortedFlows(clusters, flowsSize);
    
    // Free all allocated memory
    free(parsedParams);
    freeDistanceMatrix(distance_matrix, flowsSize);
    freeClusters(clusters, flowsSize);
    return 0;
}