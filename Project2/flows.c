#include<stdio.h>
#include<stdlib.h>
// #include<string.h>
#include<math.h>

#define IP_BYTES 4
#define PARAMS_COUNT 4

typedef struct { //struct for flow
    int flow_id;
    unsigned char src_ip[IP_BYTES];//store IP as 4 bytes
    unsigned char dest_ip[IP_BYTES];//store IP as 4 bytes
    int total_bytes;
    float flow_duration;
    int packet_count;
    float avg_int_arr_time;
}Flow;

typedef struct { //struct for cluster
    Flow *flows;
    int count;
}Cluster;

// Read flows from file into allocated memory
Flow *read_flows(FILE *file, int flowsSize) { 
    
    Flow *flows = malloc(flowsSize * sizeof(Flow));

    if(flows == NULL) { //memory allocation error handling
        perror("Failed to allocate memory for flows");
        exit(EXIT_FAILURE);
    }

    for(int i = 0; i < flowsSize; i++) {//read each flow
        Flow temp;
        // Parse flow data: id, src_ip, dest_ip, bytes, duration, packets, interarrival_time
        int result = fscanf(file, "%d %hhu.%hhu.%hhu.%hhu %hhu.%hhu.%hhu.%hhu %d %f %d %f",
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
        
        flows[i] = temp;
    }
    return flows;
}

float calculate_distance(Cluster *a, Cluster *b, float params[PARAMS_COUNT]) {
    if(a->count == 0 || b->count == 0) {
        return -1; // Return a large distance if one of the clusters is empty
    }
    float avr_distance = 0;
    for(int i = 0; i < a->count; i++) {
        float a_avr_dist = 0;
        for(int j = 0; j < b->count; j++) {
            // vypočítat jako váženou Euklidovskou vzdálenost
            int byte_diff = a->flows[i].total_bytes - b->flows[j].total_bytes;
            float time_diff = a->flows[i].flow_duration - b->flows[j].flow_duration;
            float avg_t_diff = a->flows[i].avg_int_arr_time - b->flows[j].avg_int_arr_time;

            float avg_packet_length_a = (float)a->flows[i].total_bytes /        
                                       a->flows[i].packet_count;
            float avg_packet_length_b = (float)b->flows[j].total_bytes /
                                       b->flows[j].packet_count;

            float avg_packet_length_diff = avg_packet_length_a -
                                           avg_packet_length_b;
            float result = sqrtf((params[0] * byte_diff * byte_diff) +
                         (params[1] * time_diff * time_diff) +
                         (params[2] * avg_t_diff * avg_t_diff) +
                         (params[3] * avg_packet_length_diff * avg_packet_length_diff));
            a_avr_dist += result;
        }
        avr_distance += a_avr_dist / b->count;
    }
    return avr_distance / a->count;
}

void merge_clusters(Cluster *a, Cluster *b) {
    
    a->count += b->count;
    a->flows = realloc(a->flows, (a->count) * sizeof(Flow));
    for(int i = 0; i < b->count; i++) {
        a->flows[a->count-b->count + i] = b->flows[i];
    }
    b->count = 0;
    free(b->flows);
}

void sortFlowsInCluster(Cluster *cluster) {
    for(int i = 0; i < cluster->count - 1; i++) {
        for(int j = 0; j < cluster->count - i - 1; j++) {
            if(cluster->flows[j].flow_id > cluster->flows[j + 1].flow_id) {
                Flow temp = cluster->flows[j];
                cluster->flows[j] = cluster->flows[j + 1];
                cluster->flows[j + 1] = temp;
            }
        }
    }
}

void sortClusters(Cluster *clusters, int flowsSize) {
    for(int i = 0; i < flowsSize - 1; i++) {
        for(int j = 0; j < flowsSize - i - 1; j++) {
            if(clusters[j].flows[0].flow_id > clusters[j + 1].flows[0].flow_id) {
                Cluster temp = clusters[j];
                clusters[j] = clusters[j + 1];
                clusters[j + 1] = temp;
            }
        }
    }
}

int main(int argc, char *argv[]) {
   
    char *filename;
    int N, flowsSize;
    FILE *file;
    float params[PARAMS_COUNT] = {1.0, 1.0, 1.0, 1.0}; // default weights
    
    if(argc >= 1) { //do we have file name?
        filename = argv[1];
        file = fopen(filename, "r");
        if (file == NULL) {
            perror("Error opening file");
            return 1;
        }
        if(fscanf(file, "count=%d", &flowsSize) != 1 || flowsSize <= 0) {
            fprintf(stderr, "Error reading count from file\n");
            fclose(file);
            return 1;
        }
        N = flowsSize;
    }else{//no file name = error
        fprintf(stderr, "Usage: %s SOUBOR [N WB WT WD WS]\n", argv[0]);
        return 1;
    }
    if (argc == 7) {//we have all parameters
        if(atoi(argv[2]) <= 0){
            fprintf(stderr, "N must be positive integer\n");
            fclose(file);
            return 1;
        }
        N = atoi(argv[2]);
        params[0] = atof(argv[3]);
        params[1] = atof(argv[4]);
        params[2] = atof(argv[5]);
        params[3] = atof(argv[6]);
    }else if(argc != 2){ //invalid number of arguments
        fprintf(stderr, "Usage: %s SOUBOR [N WB WT WD WS]\n", argv[0]);
        fclose(file);
        return 1;
    }


    Flow *flows = read_flows(file, flowsSize); //read flows from file
    fclose(file);

    Cluster *clusters = malloc(flowsSize * sizeof(Cluster));//allocate memory for clusters

    for(int i = 0; i < flowsSize; i++) { //initialize clusters(1 cluster = 1 flow)
        clusters[i].flows = malloc(sizeof(Flow));
        clusters[i].flows[0] = flows[i];
        clusters[i].count = 1;
    }
    free(flows);// flows are now in clusters

    float distance_matrix[flowsSize][flowsSize]; 
    //fill distance matrix
    for(int i = 0; i < flowsSize; i++) { 
        distance_matrix[i][i] = -1;    //diagonal
        for(int j = i+1; j < flowsSize; j++) {//upper triangle
            distance_matrix[i][j] = calculate_distance(&clusters[i], &clusters[j], params);
            distance_matrix[j][i] = distance_matrix[i][j];//lower triangle
        }
    }
    int n = flowsSize;//current number of clusters
    while(n > N) { //cycle do decrease number of clusters to N
    //find the two closest clusters
        float min_distance = -1;
        int min_i = 0, min_j = 0;
        for(int i = 0; i < flowsSize; i++) {
            if(clusters[i].count == 0) continue; //skip merged clusters
            for(int j = i+1; j < flowsSize; j++) {
                if(clusters[j].count == 0) continue; //skip merged clusters 
                if((distance_matrix[i][j] < min_distance || min_distance == -1) && 
                    distance_matrix[i][j] != -1) {
                    min_distance = distance_matrix[i][j];
                    min_i = i;
                    min_j = j;
                }
            }
        }
        
    //merge clusters
        merge_clusters(&clusters[min_i], &clusters[min_j]); 

    // recalculate distances
        for(int k = 0; k < flowsSize; k++) {
            if(k != min_i) {//recalculate row and column of cluster min_i
                distance_matrix[min_i][k] = calculate_distance(&clusters[min_i], &clusters[k], params);
                distance_matrix[k][min_i] = distance_matrix[min_i][k];
            }
            distance_matrix[min_j][k] = -1; //invalidate min_j cluster row and column
            distance_matrix[k][min_j] = -1;
        }

    //decrease number of clusters
        n--;
        
    }
    
    printf("Clusters:\n"); //// printing results
    int cludster_index = 0;
    if(N == flowsSize) sortClusters(clusters, flowsSize);
    for(int i = 0; i < flowsSize; i++) {
        if(clusters[i].count == 0) continue;
        printf("cluster %d: ", cludster_index++);
        if(clusters[i].count > 1) sortFlowsInCluster(&clusters[i]);
        for(int j = 0; j < clusters[i].count; j++) {
            printf("%d ", clusters[i].flows[j].flow_id);
        }
        printf("\n");
        free(clusters[i].flows);
    }
    free(clusters);
    return 0;
}