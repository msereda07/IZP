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
    int flowsCount;
    int N;
    float WB;
    float WT;
    float WD;
    float WS;
} Params;

//======================== MEMORY MANAGMENT ========================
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

//======================== ERROR HANDLING ========================
void usageError(char *binFileName, char *msg){
    fprintf(stderr, "Wrong Usage\nUsage: %s SOUBOR [N WB WT WD WS]\n%s \n",binFileName, msg);
    exit(1);
}
void fileError(char* fileName, char* msg){
    fprintf(stderr, "Error while working with %s:%s", fileName, msg);
    exit(1);
}

//======================== ARGUMENT PARSING ========================
Params handleArgs(int argc, char *argv[]) {
    char *binFileName = argv[0];
    if(argc < ARGC_FILE_ONLY) 
        usageError(binFileName, "No file");
    
    Params params = {
        .FileName = argv[1],
        .N = -1,
        .WB = 1.0, .WT = 1.0, .WD = 1.0, .WS = 1.0
    };
    
    if(argc > ARGC_FILE_ONLY && argc < ARGC_WITH_PARAMS) 
        usageError(binFileName, "Not enough parameters.\n");
    
    if(argc == ARGC_WITH_PARAMS) {
        params.N = atoi(argv[2]);
        if(params.N <= 0) {
            usageError(binFileName, "N must be a positive integer\n");
        }
        params.WB = atof(argv[3]);
        params.WT = atof(argv[4]);
        params.WD = atof(argv[5]);
        params.WS = atof(argv[6]);
    }
    return params;
}

// Read flows from file into allocated memory
Flow readFlow(FILE *file) { 
    Flow flow;
    // Use intermediate int variables to prevent stack corruption if %hhu is not supported correctly
    unsigned int src[4], dest[4];
    
    int result = fscanf(file,
                       "%d %u.%u.%u.%u %u.%u.%u.%u %d %f %d %f",
                        &flow.flow_id,
                        &src[0], &src[1], &src[2], &src[3],
                        &dest[0], &dest[1], &dest[2], &dest[3],
                        &flow.total_bytes, &flow.flow_duration, &flow.packet_count, &flow.avg_int_arr_time);
    
    if (result == EOF) {
        fileError("", "reading flow(EOF)");
    }
    if (result != 13) {
        fileError("", "reading flow(format error)");
    }

    for(int i=0; i<4; i++) {
        flow.src_ip[i] = (unsigned char)src[i];
        flow.dest_ip[i] = (unsigned char)dest[i];
    }

    return(flow);
}

//======================== DISTANCE CALCULATION ========================
float getAvgPacketLength(Flow flow){
    return flow.packet_count > 0 ? (float)flow.total_bytes / flow.packet_count : 0.0f;
}

float calculateDistance4Flows(Flow a, Flow b, Params params){
    // Cast to double to prevent integer overflow when squaring large byte counts
    double b_diff = (double)a.total_bytes - b.total_bytes;
    float t_diff = a.flow_duration - b.flow_duration;
    float avg_t_diff = a.avg_int_arr_time - b.avg_int_arr_time;
    float avg_p_length_diff = getAvgPacketLength(a) - getAvgPacketLength(b);
    
    return(sqrtf(params.WB * b_diff * b_diff +
                 params.WT * t_diff * t_diff +
                 params.WD * avg_t_diff * avg_t_diff +
                 params.WS * avg_p_length_diff * avg_p_length_diff));
}

//======================== INITIALIZATION ========================
void initClustersAndMatrix(Cluster **clusters_ptr, float **distMat_ptr, Params *params, FILE *file) {
    int fc = params->flowsCount;
    *clusters_ptr = ALLOCATE(fc * sizeof(Cluster));
    // Allocate flattened 2D matrix for distances
    *distMat_ptr = ALLOCATE(fc * fc * sizeof(float));
    float *distMat = *distMat_ptr;

    // 1. Read ALL flows first
    for(int i = 0; i < fc; i++) {
        (*clusters_ptr)[i].flows = ALLOCATE(1 * sizeof(Flow));
        (*clusters_ptr)[i].flows[0] = readFlow(file);
        (*clusters_ptr)[i].count = 1;
    }

    // 2. Calculate distances (Upper Triangle Only)
    // Now that all flows are read, we can safely access any cluster[j]
    for(int i = 0; i < fc; i++) {
        // Set diagonal to infinity (distance to self)
        distMat[i * fc + i] = INFINITY;

        for(int j = i + 1; j < fc; j++){
            float dist = calculateDistance4Flows((*clusters_ptr)[i].flows[0], (*clusters_ptr)[j].flows[0], *params);
            distMat[i * fc + j] = dist;
        }
    }
}

//======================== CLUSTERING HELPERS ========================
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
    Params parsedParams = handleArgs(argc, argv);
    FILE *file = fopen(parsedParams.FileName, "r");
    if (file == NULL) fileError(parsedParams.FileName, "cannot open");
    
    if(fscanf(file, "count=%d", &parsedParams.flowsCount) != 1 || parsedParams.flowsCount <= 0) {
        fclose(file);
        fileError(parsedParams.FileName, "invalid count");
    }
    
    Cluster *clusters = NULL;

    // OPTIMIZATION: N=1 Case (Fast Path)
    if(parsedParams.N == 1) { 
        // Allocate full array to be compatible with freeClusters/print functions
        clusters = ALLOCATE(parsedParams.flowsCount * sizeof(Cluster));
        
        // Initialize all clusters to empty first
        for(int i = 0; i < parsedParams.flowsCount; i++) {
            clusters[i].count = 0;
            clusters[i].flows = NULL;
        }

        // Put ALL flows into the first cluster (cluster 0)
        clusters[0].count = parsedParams.flowsCount;
        clusters[0].flows = ALLOCATE(parsedParams.flowsCount * sizeof(Flow));
        
        for(int i = 0; i < parsedParams.flowsCount; i++) {
            clusters[0].flows[i] = readFlow(file);
        }
        fclose(file);
        
        // No matrix calculation or merging loop needed.
        
    } else {
        // NORMAL PATH: Hierarchical Clustering with NN Chain (O(N^2))
        float *distMat = NULL;
        initClustersAndMatrix(&clusters, &distMat, &parsedParams, file);
        fclose(file);
        
        int fc = parsedParams.flowsCount;
        int current_clusters = fc;
        int target_clusters = (parsedParams.N > 0) ? parsedParams.N : 1;

        // Stack for NN Chain
        int *chain = ALLOCATE(fc * sizeof(int));
        int chain_len = 0;

        // Start with the first active cluster (0 is always active initially)
        chain[chain_len++] = 0;

        while(current_clusters > target_clusters) {
            // If chain is empty, pick an arbitrary active cluster
            if (chain_len == 0) {
                for(int i = 0; i < fc; i++) {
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
            int nn = -1;
            float min_dist = INFINITY;

            for(int i = 0; i < fc; i++) {
                if(i == current || clusters[i].count == 0) continue;

                // Access distance matrix safely (Upper Triangle)
                int r = (current < i) ? current : i;
                int c = (current < i) ? i : current;
                float d = distMat[r * fc + c];

                if(d < min_dist) {
                    min_dist = d;
                    nn = i;
                }
            }

            if (nn == -1) {
                // 'current' has no neighbors (isolated?), drop it from chain
                chain_len--;
                continue;
            }

            // 2. Check for Reciprocal Nearest Neighbors (RNN)
            if (chain_len > 1 && chain[chain_len - 2] == nn) {
                // RNN found: merge current and nn
                int a = current;
                int b = nn;

                // Ensure a < b so we merge b into a (keeping smaller index is arbitrary but clean)
                if (a > b) { int temp = a; a = b; b = temp; }

                // Update distances using Lance-Williams Algorithm
                int count_a = clusters[a].count;
                int count_b = clusters[b].count;
                int new_count = count_a + count_b;

                for(int k = 0; k < fc; k++) {
                    if(k == a || k == b || clusters[k].count == 0) continue;

                    // Dist(a, k)
                    int r_ak = (a < k) ? a : k;
                    int c_ak = (a < k) ? k : a;
                    float dist_ak = distMat[r_ak * fc + c_ak];

                    // Dist(b, k)
                    int r_bk = (b < k) ? b : k;
                    int c_bk = (b < k) ? k : b;
                    float dist_bk = distMat[r_bk * fc + c_bk];

                    // UPGMA Update
                    float new_dist = (count_a * dist_ak + count_b * dist_bk) / new_count;

                    // Update Dist(a, k)
                    distMat[r_ak * fc + c_ak] = new_dist;
                }

                // Merge b into a
                mergeClusters(&clusters[a], &clusters[b]);
                current_clusters--;

                // Remove both from chain
                chain_len -= 2;

            } else {
                // Not RNN, push nn to chain
                chain[chain_len++] = nn;
            }
        }
        
        free(chain);
        free(distMat);
        
        // Sort clusters
        sortClusters(clusters, parsedParams.flowsCount);
    }

    printClustersWithSortedFlows(clusters, parsedParams.flowsCount);

    freeClusters(clusters, parsedParams.flowsCount);
    return 0;
}