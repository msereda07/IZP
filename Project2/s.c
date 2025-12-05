/*
IZP Projekt 2: Clustering of Network Flows
@author MSD (https://github.com/msereda07)
@date   2024-11-30



*/
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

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
} Flow;

typedef struct { // struct for cluster
    Flow *flows;
    int count;
} Cluster;

typedef struct {
    char *FileName;
    int flowsCount; // total number of input flows
    int N; //target number of clusters
    float WB;
    float WT;
    float WD;
    float WS;
} Params;

//======================== MEMORY HELPERS ========================
enum MemoryAction {
    Allocate=0,
    Reallocate=1
};
void *manageMemory(enum MemoryAction action, void *ptr, size_t size, const char *file, int line) {
    void *new_ptr;
    if(action == Allocate){
        new_ptr = malloc(size);
    }else{
        if(ptr == NULL){
            // Realloc with NULL is malloc
        }
        new_ptr = realloc(ptr, size);
    }
    if(new_ptr == NULL && size > 0) {
        fprintf(stderr, "\n---MEMORY %s ERROR---\n",
                action == Allocate ? "ALLOCATION" : "REALLOCATION");
        fprintf(stderr, "   File: %s, Line: %d\n", file, line);
        exit(EXIT_FAILURE);
    }
    return new_ptr;
}

#define ALLOCATE(size) manageMemory(Allocate, NULL, size, __FILE__, __LINE__)
#define REALLOCATE(var, size) manageMemory(Reallocate, var ,size, __FILE__, __LINE__)

//======================== ERROR HANDELERS ========================
void usageError(char *binFileName, char *msg){
    fprintf(stderr, "Wrong Usage\nUsage: %s SOUBOR [N WB WT WD WS]\n%s \n",binFileName, msg);
    exit(EXIT_FAILURE);
}
void fileError(char* fileName, char* msg){
    fprintf(stderr, "Error while working with %s:%s", fileName, msg);
    exit(EXIT_FAILURE);
}

//======================== ARGUMENT PARSING ========================
Params handleArgs(int argc, char *argv[]) {
    char *binFileName = argv[1];
    if(argc < ARGC_FILE_ONLY) 
        usageError(binFileName, "No file");
    
    Params params = {
        .FileName = argv[1],
        .N = -1,
        .WB = 1.0, 
        .WT = 1.0, 
        .WD = 1.0, 
        .WS = 1.0
    };
    
    if(argc > ARGC_FILE_ONLY && argc < ARGC_WITH_PARAMS) 
        usageError(binFileName, "Not enough parameters.\n");
    
    if(argc == ARGC_WITH_PARAMS) {
        #define PARAMS_N_INDEX 2
        params.N = atoi(argv[PARAMS_N_INDEX]);
        if(params.N <= 0) {
            usageError(binFileName, "N must be a positive integer");
        }
        float *weights[] = {&params.WB, &params.WT, &params.WD, &params.WS};
        for(int i = 1; i <= PARAMS_COUNT; i++) {
            *weights[i-1] = atof(argv[PARAMS_N_INDEX + i]);
        }
    }
    return params;
}

// Read flows from file into allocated memory
Flow readFlow(FILE *file) { 
    Flow flow;
    #define IP_INDEX_0 0
    #define IP_INDEX_1 1
    #define IP_INDEX_2 2
    #define IP_INDEX_3 3
    #define EXPECTED_SCANF_ITEMS 13
    //had some problems with %hhu on some systems, so using unsigned int as intermediate
    unsigned int src[IP_BYTES], dest[IP_BYTES];
    
    int result = fscanf(file,
                       "%d %u.%u.%u.%u %u.%u.%u.%u %d %f %d %f",
                        &flow.flow_id,
                        &src[IP_INDEX_0], 
                        &src[IP_INDEX_1], 
                        &src[IP_INDEX_2], 
                        &src[IP_INDEX_3],
                        &dest[IP_INDEX_0], 
                        &dest[IP_INDEX_1], 
                        &dest[IP_INDEX_2], 
                        &dest[IP_INDEX_3],
                        &flow.total_bytes,
                        &flow.flow_duration,
                        &flow.packet_count,
                        &flow.avg_int_arr_time);
    
    if (result == EOF) {
        fileError("", "reading flow(EOF)");
    }
    if (result != EXPECTED_SCANF_ITEMS) {
        fileError("", "reading flow(format error)");
    }

    for(int i=0; i<IP_BYTES; i++) {
        flow.src_ip[i] = (unsigned char)src[i];
        flow.dest_ip[i] = (unsigned char)dest[i];
    }

    return(flow);
}

//======================== DISTANCE CALCULATION ========================
float getAvgPacketLength(Flow flow){
    return (flow.packet_count > 0 ? ((float)flow.total_bytes / flow.packet_count) : 0.0f);
}

float calculateDistance4Flows(Flow a, Flow b, Params params){
    // Cast to double to prevent integer overflow when squaring large byte counts
    float b_diff = (float)a.total_bytes - b.total_bytes;
    float t_diff = a.flow_duration - b.flow_duration;
    float avg_t_diff = a.avg_int_arr_time - b.avg_int_arr_time;
    // float avg_p_length_diff = a.packet_count - b.packet_count;
    float avg_p_length_diff = getAvgPacketLength(a) - getAvgPacketLength(b);
    
    return(sqrtf(params.WB * b_diff * b_diff +
                 params.WT * t_diff * t_diff +
                 params.WD * avg_t_diff * avg_t_diff +
                 params.WS * avg_p_length_diff * avg_p_length_diff));
}

//======================== INITIALIZATION ========================
void initClustersAndMatrix(Cluster **clusters_ptr, float **distMat_ptr, Params *params, FILE *file) {
    int FCount = params->flowsCount;
    *clusters_ptr = ALLOCATE(FCount * sizeof(Cluster));
    *distMat_ptr = ALLOCATE(FCount * FCount * sizeof(float));
    float *distMat = *distMat_ptr;

    
    for(int i = 0; i < FCount; i++) {
        (*clusters_ptr)[i].flows = ALLOCATE(1 * sizeof(Flow));
        (*clusters_ptr)[i].flows[0] = readFlow(file);
        (*clusters_ptr)[i].count = 1;
    }

    // 2. Calculate distances (Upper Triangle Only)
    for(int i = 0; i < FCount; i++) {
        // Set diagonal to infinity (distance to self)
        distMat[i * FCount + i] = INFINITY;
        //fill upper triangle
        for(int j = i + 1; j < FCount; j++){
            float dist = calculateDistance4Flows((*clusters_ptr)[i].flows[0], (*clusters_ptr)[j].flows[0], *params);
            distMat[i * FCount + j] = dist;
        }
    }
}
//======================== DISTANCE UPDATE ========================
// Update distances using Lance-Williams Algorithm (UPGMA)
void updateDistancesLanceWilliams(Cluster *clusters, float *distMat, int FCount, int a, int b) {
    int count_a = clusters[a].count;
    int count_b = clusters[b].count;
    int new_count = count_a + count_b;

    for(int k = 0; k < FCount; k++) {
        if(k == a || k == b || clusters[k].count == 0) continue;
        
        // Dist(a, k)
        int r_ak = (a < k) ? a : k;
        int c_ak = (a < k) ? k : a;
        float dist_ak = distMat[r_ak * FCount + c_ak];

        // Dist(b, k)
        int r_bk = (b < k) ? b : k;
        int c_bk = (b < k) ? k : b;
        float dist_bk = distMat[r_bk * FCount + c_bk];

        // UPGMA Update
        float new_dist = (count_a * dist_ak + count_b * dist_bk) / new_count;

        // Update Dist(a, k)
        distMat[r_ak * FCount + c_ak] = new_dist;
    }
}

//======================== CLUSTERING HELPERS ========================
// Find nearest neighbor of cluster 'current' among active clusters
int findNearestNeighbor(float *distMat, Cluster *clusters, int FCount, int current) {
    int nn = -1;
    float min_dist = INFINITY;
    for(int i = 0; i < FCount; i++) {
        if(i == current || clusters[i].count == 0) continue;
        // Access distance matrix safely (Upper Triangle)
        int r = (current < i) ? current : i;
        int c = (current < i) ? i : current;
        float d = distMat[r * FCount + c];
        if(d < min_dist) {
            min_dist = d;
            nn = i;
        }
    }
    return nn;
}

// Merge cluster b into cluster a
void mergeClusters(Cluster *a, Cluster *b) {
    a->flows = REALLOCATE(a->flows, (a->count + b->count) * sizeof(Flow));
    for(int i = 0; i < b->count; i++) {
        a->flows[a->count + i] = b->flows[i];
    }
    a->count += b->count;
    b->count = 0;
    free(b->flows);
    b->flows = NULL; 
}


void freeClusters(Cluster *clusters, int flowsSize) {
    if(clusters != NULL) {
        for(int i = 0; i < flowsSize; i++) {
            if(clusters[i].flows != NULL) {
                free(clusters[i].flows);
            }
        }
        free(clusters);
    }
}

//======================== SORTING ========================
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
            // Push empty clusters to the end
            if (clusters[j].count == 0) {
                Cluster temp = clusters[j];
                clusters[j] = clusters[j + 1];
                clusters[j + 1] = temp;
                continue;
            }
            if (clusters[j+1].count == 0) continue;

            if(clusters[j].flows[0].flow_id > clusters[j + 1].flows[0].flow_id) {
                Cluster temp = clusters[j];
                clusters[j] = clusters[j + 1];
                clusters[j + 1] = temp;
            }
        }
    }
}

//======================== OUTPUT ========================
void printClustersWithSortedFlows(Cluster *clusters, int flowsSize) {
    printf("Clusters:\n");
    int cluster_index = 0;
    for(int i = 0; i < flowsSize; i++) {
        if(clusters[i].count == 0) continue;
        
        printf("cluster %d: ", cluster_index++);
        if(clusters[i].count > 1) {
            sortFlowsInCluster(&clusters[i]);
        }
        for(int j = 0; j < clusters[i].count; j++) {
            printf("%d ", clusters[i].flows[j].flow_id);
        }
        printf("\n");
    }
}

//======================== MAIN ========================
int main(int argc, char *argv[]) {
    Params parsedParams = handleArgs(argc, argv);// read args

    FILE *file = fopen(parsedParams.FileName, "r");
    if (file == NULL) fileError(parsedParams.FileName, "cannot open");
    
    if(fscanf(file, "count=%d", &parsedParams.flowsCount) != 1 || parsedParams.flowsCount <= 0) {
        fclose(file);
        fileError(parsedParams.FileName, "invalid count");
    }// read flow count from file
    
    Cluster *clusters = NULL;

    float *distMat = NULL;
    initClustersAndMatrix(&clusters, &distMat, &parsedParams, file);
    fclose(file);

    if(parsedParams.N == 1) { // OPTIMIZATION: N=1 Case (Fast Path)
        // Merge all clusters into the first one
        for(int i = 1; i < parsedParams.flowsCount; i++) {
            mergeClusters(&clusters[0], &clusters[i]);
        }
        
    } else {
        int FCount = parsedParams.flowsCount;
        int current_clusters = FCount;
        int target_clusters = (parsedParams.N > 0) ? parsedParams.N : 1;

        // Stack for NN Chain
        int *chain = ALLOCATE(FCount * sizeof(int));
        int chain_len = 0;

        // Start with the first active cluster (0 is always active initially)
        chain[chain_len++] = 0;

        while(current_clusters > target_clusters) {
            // If chain is empty, pick an arbitrary active cluster
            if (chain_len == 0) {
                for(int i = 0; i < FCount; i++) {
                    if(clusters[i].count > 0) {
                        chain[chain_len++] = i;
                        break;
                    }
                }
                // If we still have no chain, we are done (should not happen if current > target)
                if (chain_len == 0) break;
            }

            int current = chain[chain_len - 1];

            // 1. Find Nearest Neighbor (NN) of 'current'
            int nn = findNearestNeighbor(distMat, clusters, FCount, current);

            // 'current' has no neighbors (isolated?), drop it from chain
            if (nn == -1) {chain_len--;continue;}

            // 2. Check for Reciprocal Nearest Neighbors (RNN)
            if (chain_len > 1 && chain[chain_len - 2] == nn) {
                // RNN found: merge current and nn
                int a = current;
                int b = nn;
                if (a > b) { int temp = a; a = b; b = temp; }//using only top triangle

                updateDistancesLanceWilliams(clusters, distMat, FCount, a, b);

                mergeClusters(&clusters[a], &clusters[b]);
                current_clusters--;
                chain_len -= 2;
            } else {
                // Not RNN, push nn to chain
                chain[chain_len++] = nn;
            }
        }
        
        free(chain);
        free(distMat);
        
        // Sort clusters
        if(parsedParams.N == parsedParams.flowsCount) sortClusters(clusters, parsedParams.flowsCount);
    }

    printClustersWithSortedFlows(clusters, parsedParams.flowsCount);

    freeClusters(clusters, parsedParams.flowsCount);
    return 0;
}