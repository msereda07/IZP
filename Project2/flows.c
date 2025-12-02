#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<stdbool.h>

// Define constants for array indices and parameters
#define IP_BYTES 4
#define PARAMS_COUNT 4
#define ARGC_FILE_ONLY 2
#define ARGC_WITH_PARAMS 7

typedef struct { // struct for flow
    int flow_id;
    unsigned char src_ip[IP_BYTES];
    unsigned char dest_ip[IP_BYTES];
    int total_bytes;
    float flow_duration;
    int packet_count;
    float avg_int_arr_time;
}Flow;

typedef struct { // struct for cluster
    Flow *flows;
    int count;
    int countOld;
}Cluster;

typedef struct {
    char *FileName;
    int N;
    float WB;
    float WT;
    float WD;
    float WS;
    int flowsCount; // total number of flows
}Params;
Params params;

// -----------------------------MACROS FOR MEMORY MANAGEMENT-----------------------------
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

// -----------------------------ERRORS-----------------------

void UsageError(char *fileName, char *msg){
    fprintf(stderr, "Wrong Usage\n Usage: %s SOUBOR [N WB WT WD WS]\n %s \n",fileName, msg);
    exit(1);
}
void fileError(char *fileName, char *msg){
    fprintf(stderr, "File Error: %s - %s\n", fileName, msg);
    exit(1);
}




void handleArgs(int argc, char *argv[]) {
    char *fileName = argv[0];
    if(argc < ARGC_FILE_ONLY) 
        UsageError(fileName, "No file specified");
    
    params.FileName = argv[1];
    params.N = -1;
    params.WB = 1.0;
    params.WT = 1.0;
    params.WD = 1.0;
    params.WS = 1.0;
    params.flowsCount = 0;
    
    if(argc > ARGC_FILE_ONLY && argc < ARGC_WITH_PARAMS) 
        UsageError(fileName, "Not enough parameters");
    
    if(argc == ARGC_WITH_PARAMS) {
        #define PARAMS_N_INDEX 2
        params.N = atoi(argv[PARAMS_N_INDEX]);
        if(params.N <= 0) {
            UsageError(fileName, "N must be a positive integer");
        }
        float *weights[] = {&params.WB, &params.WT, &params.WD, &params.WS};
        for(int i = 1; i <= PARAMS_COUNT; i++) {
            *weights[i-1] = atof(argv[PARAMS_N_INDEX + i]);
        }
    }
}
// Read flows from file into allocated memory
Flow readFlow(FILE *file) { 
    Flow flow;
    // Define IP index constants for parsing
    #define IP_INDEX_0 0
    #define IP_INDEX_1 1
    #define IP_INDEX_2 2
    #define IP_INDEX_3 3
    // Parse flow data: id, src_ip, dest_ip, bytes, duration, packets, interarrival_time
    int result = fscanf(file,
                       "%d %hhu.%hhu.%hhu.%hhu %hhu.%hhu.%hhu.%hhu %d %f %d %f",
                        &flow.flow_id,
                        &flow.src_ip[IP_INDEX_0], 
                        &flow.src_ip[IP_INDEX_1], 
                        &flow.src_ip[IP_INDEX_2], 
                        &flow.src_ip[IP_INDEX_3],
                        &flow.dest_ip[IP_INDEX_0], 
                        &flow.dest_ip[IP_INDEX_1], 
                        &flow.dest_ip[IP_INDEX_2], 
                        &flow.dest_ip[IP_INDEX_3],
                        &flow.total_bytes,
                        &flow.flow_duration,
                        &flow.packet_count,
                        &flow.avg_int_arr_time);
    if (result == EOF) { //exit on EOF
        fileError("", "reading flow(EOF)");
    }
    return(flow);
}
// -------- DISTANCE CALCULATIONS --------

// Calculate weighted Euclidean distance between two clusters
float getAvgPacketLength(Flow flow){
    return flow.packet_count > 0 ? (float)flow.total_bytes / flow.packet_count : 0.0f;
}
float calculateDistance4Flows(Flow a, Flow b){
    int b_diff = a.total_bytes - b.total_bytes;
    float t_diff = a.flow_duration - b.flow_duration;
    float avg_t_diff = a.avg_int_arr_time - b.avg_int_arr_time;
    float avg_p_length_diff = getAvgPacketLength(a) - getAvgPacketLength(b);
    
    return sqrtf(params.WB * b_diff * b_diff +
                 params.WT * t_diff * t_diff +
                 params.WD * avg_t_diff * avg_t_diff +
                 params.WS * avg_p_length_diff * avg_p_length_diff);
}
void recalculateDistance4Clusters(Cluster *clusters, int pos[2] ,float **matrix) {
    Cluster a = clusters[pos[0]];
    Cluster b = clusters[pos[1]];
    
    if(a.count == 0 || b.count == 0) {
        matrix[pos[0]][pos[1]] = INFINITY;
        return;
    }

    float sum = matrix[pos[0]][pos[1]] * (a.countOld * b.countOld); // previous sum
    for(int i = a.countOld; i < a.count; i++) {
        for(int j = 0; j < b.count; j++) {
            sum += calculateDistance4Flows(a.flows[i], b.flows[j]);
        }
    }
    // node->sum += sum; 
    matrix[pos[0]][pos[1]] = sum / ( a.count * b.count );
}
void recalculateMatrix4Clusters(Cluster *clusters, int pos[2] ,float **matrix) {
    //pos(merged cluster, empty cluster)
    for(int i = 0; i < params.flowsCount; i++) {
        if(i != pos[0] && i != pos[1]) {
            if(i < pos[0]) {
                recalculateDistance4Clusters(clusters, (int[]){i, pos[0]}, matrix);
            }else{
                recalculateDistance4Clusters(clusters, (int[]){pos[0], i}, matrix);
            }
        }
        // if(i < pos[0]) {
        //     recalculateDistance4Clusters(clusters, (int[]){i, pos[0]}, matrix);
        // }else if(i > pos[0] && i != pos[1]) {
        //     recalculateDistance4Clusters(clusters, (int[]){pos[0], i}, matrix);
        // }
        if(i < pos[1]) {
            matrix[i][pos[1]] = INFINITY; // mark as empty
        }else{
            matrix[pos[1]][i] = INFINITY; // mark as empty
        }
    }
}
// -------- MATRIX OPERATIONS --------
// Find the two nearest clusters and return their indices
int *findMinInMatrix(float **matrix, int size) {
    // Allocate array for two indices
    float min_distance = INFINITY;
    int *min_pos = ALLOCATE(2 * sizeof(int));
    min_pos[0] = 0;
    min_pos[1] = 1;
    
    
    for(int i = 0; i < size; i++) {
        if(matrix[i][i] == 0) {
            continue; // skip merged clusters
        }
        for(int j = i + 1; j < size; j++) {
            if(matrix[j][j] == 0) {
                continue; // skip merged clusters
            }
            // Check if this is new minimum distance
            if(matrix[i][j] < min_distance){
                min_distance = matrix[i][j];
                min_pos[0] = i;
                min_pos[1] = j;
            }
        }
    }
    return min_pos;
}

// Merge cluster b into cluster a and mark b as empty
void mergeClusters(Cluster *clusters, int pos[2]) {
    Cluster *a = &clusters[pos[0]];
    Cluster *b = &clusters[pos[1]];

    a->countOld = a->count; // Store old count of cluster a
    b->countOld = b->count; // Store old count of cluster b
    a->count += b->count;// Update cluster a count
    // b->count = 0; // Mark cluster b as empty

    // Reallocate memory for merged flows
    a->flows = REALLOCATE(a->flows, (a->count) * sizeof(Flow));
    
    for(int i = 0; i < b->count; i++) {// Copy flows from cluster b to cluster a-------------------------------------
        a->flows[a->count - b->count + i] = b->flows[i];
    }
    
    b->count = 0; // Mark cluster b as empty
    free(b->flows);
    b->flows = NULL; 
}
void sortFlowsInCluster(Cluster *cluster) { // 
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
void printClustersWithSortedFlows(Cluster *clusters_ptr) {
    printf("Clusters:\n");
    int cluster_index = 0;
    // Print all clusters with member flows
    for(int i = 0; i < params.flowsCount; i++) {
        if(clusters_ptr[i].count == 0) {
            continue; // skip empty clusters
        }
        printf("cluster %d: ", cluster_index++);
        // Sort flows in cluster if multiple flows
        if(clusters_ptr[i].count > 1) {
            sortFlowsInCluster(&clusters_ptr[i]);
        }
        // Print all flow ids in cluster
        for(int j = 0; j < clusters_ptr[i].count; j++) {
            printf("%d ", clusters_ptr[i].flows[j].flow_id);
        }
        printf("\n");
    }
}

void initClustersAndMatrix(Cluster *clusters, float **matrix, FILE *file){
    clusters = ALLOCATE(params.flowsCount * sizeof(Cluster));
    matrix = ALLOCATE(params.flowsCount * sizeof(float*));
    for(int i = 0; i < params.flowsCount; i++) {
        // Allocate row i of matrix
        matrix[i] = ALLOCATE(params.flowsCount * sizeof(float));
        
        // Initialize matrix row to INFINITY
        for(int k = 0; k < params.flowsCount; k++) {
            matrix[i][k] = INFINITY;
        }

        /* initialize cluster i */
        clusters[i].flows = ALLOCATE(1 * sizeof(Flow));
        clusters[i].flows[0] = readFlow(file);
        clusters[i].count = 1;
        clusters[i].countOld = 0;

        // Calculate distances between cluster i and all previous clusters
        for(int j = 0; j < i; j++){
            int pos[2] = {j, i};
            recalculateDistance4Clusters(clusters, pos, matrix);
        }
    }
}

void freeClusters(Cluster *clusters) {
    if(clusters != NULL) {
        for(int i = 0; i < params.flowsCount; i++) {
            if(clusters[i].flows != NULL) {
                free(clusters[i].flows);
                clusters[i].flows = NULL;
            }
        }
        free(clusters);
        clusters = NULL;
    }
}   
// void freeDistanceMatrix(float **matrix) {
//     if(matrix != NULL) {
//         for(int i = 0; i < params.flowsCount; i++) {
//             if(matrix[i] != NULL) {
//                 free(matrix[i]);
//             }
//         }
//         free(matrix);
//     }
// }
void freeDistanceMatrix(float **matrix) {
    if(matrix != NULL) {
        for(int i = 0; i < params.flowsCount; i++) {
            if(matrix[i] != NULL) {
                free(matrix[i]);
            }
        }
        free(matrix);
    }
}
int main(int argc, char *argv[]) {
    // char *filename;
    handleArgs(argc, argv);
    FILE *file = fopen(params.FileName, "r");
    if (file == NULL) {
        fileError(params.FileName, "cannot open");
    }
    
    if(fscanf(file, "count=%d", &params.flowsCount) != 1 || params.flowsCount <= 0) {
        fclose(file);
        fileError(params.FileName, "invalid count");
    }
    Cluster *clusters = NULL;
    if(params.N == -1) params.N = params.flowsCount; // default N = number of flows
    if(params.N == 1) { // `all flows into one cluster
        clusters = ALLOCATE(sizeof(Cluster));
        clusters->flows = ALLOCATE(params.flowsCount * sizeof(Flow));
        clusters->count = params.flowsCount;
        for(int i = 0; i < params.flowsCount; i++) {
            clusters->flows[i] = readFlow(file);
        }
        fclose(file);
        
        // printClustersWithSortedFlows(clusters);
    }else{
        float **distanceMatrix = NULL;
        initClustersAndMatrix(clusters, distanceMatrix, file);
        fclose(file);
        int current_clusters = params.flowsCount;
        while(current_clusters > params.N) {
            int *min_posID = findMinInMatrix(distanceMatrix, params.flowsCount); // {N*N-1/2}
            // int aCountOld = clusters[min_posID[0]].count;
            // int bCountOld = clusters[min_posID[1]].count;

            mergeClusters(clusters, min_posID);
            recalculateMatrix4Clusters(clusters, min_posID ,distanceMatrix); // {N}
            free(min_posID);
            current_clusters--;
            //merge clusters
        }
        
        freeDistanceMatrix(distanceMatrix);
        // free(clusters);
    }
    printClustersWithSortedFlows(clusters);
    freeClusters(clusters);
    return 0;
}
