#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>

//======================== CONSTANTS & MACROS ========================
#define IP_BYTES 4
#define PARAMS_COUNT 4
#define INVALID_DISTANCE -1
#define ARGC_FILE_ONLY 2
#define ARGC_WITH_PARAMS 7
#define NODE_COUNT(n) ((n) * ((n) - 1) / 2)

//======================== DATA STRUCTURES ========================
typedef struct {
    int flow_id;
    unsigned char src_ip[IP_BYTES];
    unsigned char dest_ip[IP_BYTES];
    int total_bytes;
    float flow_duration;
    int packet_count;
    float avg_int_arr_time;
} Flow;

typedef struct {
    int *flow_indices;      // Pointers to flows in original array
    int count;
    int capacity;
} Cluster;

typedef struct {
    int a;
    int b;
    float distance;
    int valid;
} Node;

typedef struct {
    char *FileName;
    int flowsCount;
    int N;
    float WB;
    float WT;
    float WD;
    float WS;
} Params;

//======================== MEMORY MANAGEMENT ========================
void *allocateMemory(size_t size, const char *file, int line) {
    void *ptr = malloc(size);
    if(ptr == NULL) {
        fprintf(stderr, "\n❌ MEMORY ALLOCATION ERROR\n");
        fprintf(stderr, "   File: %s, Line: %d\n", file, line);
        fprintf(stderr, "   Size requested: %zu bytes\n", size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

#define ALLOCATE(size) allocateMemory(size, __FILE__, __LINE__)

//======================== ERROR HANDLING ========================
void usageError(char *binFileName, char *msg) {
    fprintf(stderr, "Wrong Usage\nUsage: %s FILE [N WB WT WD WS]\n%s\n", 
            binFileName, msg);
    exit(1);
}

void fileError(char *fileName, char *msg) {
    fprintf(stderr, "Error with file %s: %s\n", fileName, msg);
    exit(1);
}

//======================== ARGUMENT PARSING ========================
Params handleArgs(int argc, char *argv[]) {
    if(argc < ARGC_FILE_ONLY) 
        usageError(argv[0], "No file provided");
    
    Params params = {
        .FileName = argv[1],
        .N = -1,
        .WB = 1.0f,
        .WT = 1.0f,
        .WD = 1.0f,
        .WS = 1.0f,
        .flowsCount = 0
    };
    
    if(argc > ARGC_FILE_ONLY && argc < ARGC_WITH_PARAMS) 
        usageError(argv[0], "Incomplete parameters");
    
    if(argc == ARGC_WITH_PARAMS) {
        params.N = atoi(argv[2]);
        if(params.N <= 0) 
            usageError(argv[0], "N must be positive");
        
        float *weights[] = {&params.WB, &params.WT, &params.WD, &params.WS};
        for(int i = 0; i < PARAMS_COUNT; i++) {
            *weights[i] = atof(argv[3 + i]);
        }
    }
    return params;
}

//======================== FILE I/O ========================
Flow readFlow(FILE *file) {
    Flow flow;
    int result = fscanf(file,
        "%d %hhu.%hhu.%hhu.%hhu %hhu.%hhu.%hhu.%hhu %d %f %d %f",
        &flow.flow_id,
        &flow.src_ip[0], &flow.src_ip[1], &flow.src_ip[2], &flow.src_ip[3],
        &flow.dest_ip[0], &flow.dest_ip[1], &flow.dest_ip[2], &flow.dest_ip[3],
        &flow.total_bytes, &flow.flow_duration, 
        &flow.packet_count, &flow.avg_int_arr_time);
    
    if(result == EOF) 
        fileError("", "unexpected EOF while reading flow");
    
    return flow;
}

//======================== DISTANCE CALCULATION ========================
static inline float getAvgPacketLength(Flow *flow) {
    return flow->packet_count > 0 ? 
           (float)flow->total_bytes / flow->packet_count : 0.0f;
}

static inline float calculatePairDistance(Flow *a, Flow *b, Params *params) {
    int byte_diff = a->total_bytes - b->total_bytes;
    float time_diff = a->flow_duration - b->flow_duration;
    float arr_diff = a->avg_int_arr_time - b->avg_int_arr_time;
    float pkt_diff = getAvgPacketLength(a) - getAvgPacketLength(b);
    
    return sqrtf(params->WB * byte_diff * byte_diff +
                 params->WT * time_diff * time_diff +
                 params->WD * arr_diff * arr_diff +
                 params->WS * pkt_diff * pkt_diff);
}

float calculateDistance(Cluster *a, Cluster *b, Flow *flows, Params *params) {
    if(a->count == 0 || b->count == 0) 
        return INVALID_DISTANCE;

    float total_distance = 0.0f;
    
    for(int i = 0; i < a->count; i++) {
        for(int j = 0; j < b->count; j++) {
            total_distance += calculatePairDistance(
                &flows[a->flow_indices[i]], 
                &flows[b->flow_indices[j]], 
                params);
        }
    }
    
    return total_distance / (a->count * b->count);
}

//======================== CLUSTER INITIALIZATION ========================
void initClustersAndNodesFromFile(Params *params, Flow **flows_ptr,
                                   Cluster **clusters_ptr, Node **nodes_ptr) {
    FILE *file = fopen(params->FileName, "r");
    if(file == NULL) 
        fileError(params->FileName, "cannot open");
    
    if(fscanf(file, "count=%d", &params->flowsCount) != 1 || params->flowsCount <= 0) {
        fclose(file);
        fileError(params->FileName, "invalid count");
    }

    // Allocate flows array once
    *flows_ptr = ALLOCATE(params->flowsCount * sizeof(Flow));
    for(int i = 0; i < params->flowsCount; i++) {
        (*flows_ptr)[i] = readFlow(file);
    }
    fclose(file);

    int nodeCount = NODE_COUNT(params->flowsCount);
    *clusters_ptr = ALLOCATE(params->flowsCount * sizeof(Cluster));
    *nodes_ptr = ALLOCATE(nodeCount * sizeof(Node));
    
    // Initialize clusters with indices pointing to flows
    for(int i = 0; i < params->flowsCount; i++) {
        (*clusters_ptr)[i].flow_indices = ALLOCATE(2 * sizeof(int));
        (*clusters_ptr)[i].flow_indices[0] = i;
        (*clusters_ptr)[i].count = 1;
        (*clusters_ptr)[i].capacity = 2;
    }
    
    // Build initial distance matrix
    int nodeIdx = 0;
    for(int i = 0; i < params->flowsCount; i++) {
        for(int j = 0; j < i; j++) {
            (*nodes_ptr)[nodeIdx].a = i;
            (*nodes_ptr)[nodeIdx].b = j;
            (*nodes_ptr)[nodeIdx].distance = 
                calculateDistance(&(*clusters_ptr)[i], &(*clusters_ptr)[j], *flows_ptr, params);
            (*nodes_ptr)[nodeIdx].valid = 1;
            nodeIdx++;
        }
    }
}

//======================== CLUSTERING ALGORITHM ========================
int findMinNodeId(Node *nodes, int nodeCount) {
    int min_id = -1;
    float min_dist = INFINITY;
    
    for(int i = 0; i < nodeCount; i++) {
        if(nodes[i].valid && nodes[i].distance < min_dist) {
            min_dist = nodes[i].distance;
            min_id = i;
        }
    }
    return min_id;
}

void mergeClusters(Cluster *a, Cluster *b) {
    int new_count = a->count + b->count;
    
    if(new_count > a->capacity) {
        a->capacity = new_count * 2;
        int *new_indices = ALLOCATE(a->capacity * sizeof(int));
        
        memcpy(new_indices, a->flow_indices, a->count * sizeof(int));
        
        free(a->flow_indices);
        a->flow_indices = new_indices;
    }
    
    memcpy(&a->flow_indices[a->count], b->flow_indices, b->count * sizeof(int));
    
    a->count = new_count;
    free(b->flow_indices);
    b->flow_indices = NULL;
    b->count = 0;
}

void updateNodeDistances(Node *nodes, int nodeCount, Cluster *clusters,
                         Flow *flows, Params *params, int merged_a, int merged_b) {
    for(int i = 0; i < nodeCount; i++) {
        if(!nodes[i].valid) continue;
        
        int a = nodes[i].a;
        int b = nodes[i].b;
        
        if(a == merged_b || b == merged_b) {
            nodes[i].valid = 0;
            continue;
        }
        
        if(a == merged_a || b == merged_a) {
            if(clusters[a].count > 0 && clusters[b].count > 0) {
                nodes[i].distance = calculateDistance(&clusters[a], &clusters[b], flows, params);
            } else {
                nodes[i].valid = 0;
            }
        }
    }
}

void performClustering(Cluster *clusters, Node *nodes, Flow *flows, Params *params) {
    int nodeCount = NODE_COUNT(params->flowsCount);
    int n = params->flowsCount;
    
    while(n > params->N) {
        int min_node_id = findMinNodeId(nodes, nodeCount);
        if(min_node_id == -1) break;
        
        int cluster_a = nodes[min_node_id].a;
        int cluster_b = nodes[min_node_id].b;
        
        if(cluster_a > cluster_b) {
            int temp = cluster_a;
            cluster_a = cluster_b;
            cluster_b = temp;
        }
        
        mergeClusters(&clusters[cluster_a], &clusters[cluster_b]);
        updateNodeDistances(nodes, nodeCount, clusters, flows, params, cluster_a, cluster_b);
        
        n--;
    }
}

//======================== SORTING (QUICKSORT) ========================
// Partition for quicksort
int partition(int *indices, Flow *flows, int low, int high) {
    int pivot_id = flows[indices[high]].flow_id;
    int i = low - 1;
    
    for(int j = low; j < high; j++) {
        if(flows[indices[j]].flow_id < pivot_id) {
            i++;
            int temp = indices[i];
            indices[i] = indices[j];
            indices[j] = temp;
        }
    }
    
    int temp = indices[i + 1];
    indices[i + 1] = indices[high];
    indices[high] = temp;
    
    return i + 1;
}

// Quicksort for flow indices within a cluster
void quicksortFlows(int *indices, Flow *flows, int low, int high) {
    if(low < high) {
        int pi = partition(indices, flows, low, high);
        quicksortFlows(indices, flows, low, pi - 1);
        quicksortFlows(indices, flows, pi + 1, high);
    }
}

void sortFlowsInCluster(Cluster *cluster, Flow *flows) {
    if(cluster->count > 1) {
        quicksortFlows(cluster->flow_indices, flows, 0, cluster->count - 1);
    }
}

// Comparison function for qsort (sort clusters by first flow_id)
int compare_clusters(const void *a, const void *b, void *arg) {
    Cluster *ca = (Cluster *)a;
    Cluster *cb = (Cluster *)b;
    Flow *flows = (Flow *)arg;
    
    if(ca->count == 0 && cb->count == 0) return 0;
    if(ca->count == 0) return 1;
    if(cb->count == 0) return -1;
    
    int id_a = flows[ca->flow_indices[0]].flow_id;
    int id_b = flows[cb->flow_indices[0]].flow_id;
    
    return id_a - id_b;
}

// Wrapper for qsort with context
void sortClusters(Cluster *clusters, Flow *flows, int flowsSize) {
    // Custom qsort with context (use stdlib's qsort if context not available)
    for(int i = 0; i < flowsSize - 1; i++) {
        int min_idx = i;
        for(int j = i + 1; j < flowsSize; j++) {
            if(clusters[j].count > 0 && clusters[min_idx].count > 0 &&
               flows[clusters[j].flow_indices[0]].flow_id < 
               flows[clusters[min_idx].flow_indices[0]].flow_id) {
                min_idx = j;
            }
        }
        if(min_idx != i) {
            Cluster temp = clusters[i];
            clusters[i] = clusters[min_idx];
            clusters[min_idx] = temp;
        }
    }
}

//======================== OUTPUT ========================
void printClustersWithSortedFlows(Cluster *clusters, Flow *flows, int flowsSize) {
    printf("Clusters:\n");
    int cluster_index = 0;
    
    for(int i = 0; i < flowsSize; i++) {
        if(clusters[i].count == 0) continue;
        
        sortFlowsInCluster(&clusters[i], flows);
        
        printf("cluster %d:", cluster_index++);
        for(int j = 0; j < clusters[i].count; j++) {
            printf(" %d", flows[clusters[i].flow_indices[j]].flow_id);
        }
        printf("\n");
    }
}

//======================== MEMORY CLEANUP ========================
void freeClusters(Cluster *clusters, int flowsSize) {
    if(clusters != NULL) {
        for(int i = 0; i < flowsSize; i++) {
            free(clusters[i].flow_indices);
        }
        free(clusters);
    }
}

//======================== MAIN ========================
int main(int argc, char *argv[]) {
    Params params = handleArgs(argc, argv);
    
    Flow *flows = NULL;
    Cluster *clusters = NULL;
    Node *nodes = NULL;
    initClustersAndNodesFromFile(&params, &flows, &clusters, &nodes);
    
    performClustering(clusters, nodes, flows, &params);
    
    if(params.N == params.flowsCount) {
        sortClusters(clusters, flows, params.flowsCount);
    }
    
    printClustersWithSortedFlows(clusters, flows, params.flowsCount);
    
    free(nodes);
    free(flows);
    freeClusters(clusters, params.flowsCount);
    
    return 0;
}