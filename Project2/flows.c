#include<stdio.h>
#include<stdlib.h>
// #include<string.h>
#include<math.h>

typedef struct {
    int flow_id;
    unsigned char src_ip[4];
    unsigned char dest_ip[4];
    int total_bytes;
    float flow_duration;
    int packet_count;
    float avg_interarrival_time;
}flow;



typedef struct {
    flow *flows;
    int count;
}cluster;

flow *read_flows(FILE *file, int capacity) {
    
    flow *flows = malloc(capacity * sizeof(flow));

    for(int i = 0; i < capacity; i++) {
        flow temp;
        int result = fscanf(file, "%d %hhu.%hhu.%hhu.%hhu %hhu.%hhu.%hhu.%hhu %d %f %d %f",
                            &temp.flow_id,
                            &temp.src_ip[0], &temp.src_ip[1], &temp.src_ip[2], &temp.src_ip[3],
                            &temp.dest_ip[0], &temp.dest_ip[1], &temp.dest_ip[2], &temp.dest_ip[3],
                            &temp.total_bytes,
                            &temp.flow_duration,
                            &temp.packet_count,
                            &temp.avg_interarrival_time);
        if (result == EOF) {
            break;
        }
        
        flows[i] = temp;
    }
    return flows;
}

float calculate_distance(cluster *a, cluster *b, float params[4]) {
    if(a->count == 0 || b->count == 0) {
        return -1; // Return a large distance if one of the clusters is empty
    }
    float avr_distance = 0;
    for(int i = 0; i < a->count; i++) {
        float a_avr_dist = 0;
        for(int j = 0; j < b->count; j++) {
            // Calculate distance between a->flows[i] and b->flows[j]
            float byte_diff = fabsf((float)a->flows[i].total_bytes - (float)b->flows[j].total_bytes);
            float time_diff = fabsf(a->flows[i].flow_duration - b->flows[j].flow_duration);
            float packet_diff = fabsf((float)a->flows[i].packet_count - (float)b->flows[j].packet_count);
            float interarrival_diff = fabsf(a->flows[i].avg_interarrival_time - b->flows[j].avg_interarrival_time);

            float result = sqrtf((params[0] * byte_diff * byte_diff) +
                         (params[1] * time_diff * time_diff) +
                         (params[2] * packet_diff * packet_diff) +
                         (params[3] * interarrival_diff * interarrival_diff));
            // printf("Distance between flow %d and flow %d: %f\n", a->flows[i].flow_id, b->flows[j].flow_id, result);
            a_avr_dist += result;
        }
        a_avr_dist /= b->count;
        avr_distance += a_avr_dist;
    }
    avr_distance /= a->count;


    return avr_distance;
    // return (WB * byte_diff) + (WT * time_diff) + (WD * packet_diff) + (WS * interarrival_diff);
}

void merge_clusters(cluster *a, cluster *b) {
    
    a->count += b->count;
    a->flows = realloc(a->flows, (a->count) * sizeof(flow));
    for(int i = 0; i < b->count; i++) {
        a->flows[a->count-b->count + i] = b->flows[i];
    }
    b->count = 0;
    free(b->flows);
    // Merging logic to be implemented
}

void print_cluster(cluster *c) {
    printf("Cluster with %d flows:\n", c->count);
    for(int i = 0; i < c->count; i++) {
        printf("  Flow ID %d: %d\n", i, c->flows[i].flow_id);
    }
}
void print_distance_matrix(float **matrix, int size) {
    printf("Distance Matrix:\n");
    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) {
            if(matrix[i][j] == INFINITY) {
                printf("INF ");
            } else {
                printf("%f ", matrix[i][j]);
            }
        }
        printf("\n");
    }
}
int main(int argc, char *argv[]) {
    // if (argc != 7) {
    //     fprintf(stderr, "Usage: %s SOUBOR [N WB WT WD WS]\n", argv[0]);
    //     return 1;
    // }
    char *filename = argv[1];
    int N = atoi(argv[2]);
    float WB = atof(argv[3]);
    float WT = atof(argv[4]);
    float WD = atof(argv[5]);
    float WS = atof(argv[6]);

    float params[4] = {WB, WT, WD, WS};

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    int capacity;
    fscanf(file, "count=%d", &capacity);

    flow *flows = read_flows(file, capacity);

    cluster *clusters = malloc(capacity * sizeof(cluster));
    for(int i = 0; i < capacity; i++) {
        clusters[i].flows = malloc(sizeof(flow));
        clusters[i].flows[0] = flows[i];
        clusters[i].count = 1;
    }



    float distance_matrix[capacity][capacity];
    for(int i = 0; i < capacity; i++) {
        distance_matrix[i][i] = -1;            /////////////////////////////////////////////////////////////////////
        for(int j = i+1; j < capacity; j++) {
            distance_matrix[i][j] = calculate_distance(&clusters[i], &clusters[j], params);
            distance_matrix[j][i] = distance_matrix[i][j];


            // printf("%f ", distance_matrix[i][j]); ///////degub
        }
        // printf("\n");
    }
    // print_distance_matrix((float **)distance_matrix, capacity-1);
    int n = capacity;
    while(n > N) {
        // find the two closest clusters
        //merge them
        //delete one cluster
        //decrease capacity
        //repeat
        
        float min_distance = -1;
        int min_i,min_j;
        
        for(int i = 0; i < capacity; i++) {
            if(clusters[i].count == 0) continue; //skip merged clusters //antidegub
            for(int j = i+1; j < capacity; j++) {
                if(clusters[j].count == 0) continue; //skip merged clusters and self-comparison //antidegub
                if((distance_matrix[i][j] < min_distance || min_distance == -1) && distance_matrix[i][j] != -1) {
                    // print_cluster(&clusters[i]);
                    // print_cluster(&clusters[j]);
                    min_distance = distance_matrix[i][j];
                    min_i = i;
                    min_j = j;
                    //store indices
                }
            }
        }
        
        
        
        if(min_distance == INFINITY) {        //handle errors
            fprintf(stderr, "No more clusters to merge.\n");
            break; //no more clusters to merge
        }
        if(min_i == min_j) {
            fprintf(stderr, "Error: min_i and min_j are the same.\n");
            break;
        }
        if(clusters[min_i].count == 0 || clusters[min_j].count == 0) {
            fprintf(stderr, "Error: One of the clusters to merge is already merged.\n");
            break;
        }
        
        
        
        merge_clusters(&clusters[min_i], &clusters[min_j]); //merge clusters
        
        
        
        // for(int i = 0; i < capacity; i++) { /////DEGUB
        //     if(clusters[i].count == 0) continue;
        //     printf("cluster %d:\n", i);
        //     print_cluster(&clusters[i]);
        //     // free(clusters[i].flows);
        // }
        // printf("\n");
        
        
        
        for(int k = 0; k < capacity; k++) {// recalculate distances
            if(k != min_i) {
                distance_matrix[min_i][k] = calculate_distance(&clusters[min_i], &clusters[k], params);
                distance_matrix[k][min_i] = distance_matrix[min_i][k];
            }
            distance_matrix[min_j][k] = -1; 
            distance_matrix[k][min_j] = -1;
        }
        // for(int i = 0; i < capacity; i++) {
        //     if(clusters[i].count == 0) continue; //skip merged clusters //antidegub
        //     for(int j = 0; j < capacity; j++) {
        //         printf("%f ", distance_matrix[i][j]);//degub
        //     }
        //     printf("\n");//degub
        // }
        
        n--;//decrease number of clusters
        
    }
    
    for(int i = 0; i < capacity; i++) {
        if(clusters[i].count == 0) continue;
        printf("cluster %d:\n", i);
        print_cluster(&clusters[i]);
        free(clusters[i].flows);
    }
    free(clusters);
    fclose(file);
    free(flows);
    return 0;
}