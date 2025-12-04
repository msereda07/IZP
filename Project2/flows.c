#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Define constants for array indices and parameters
#define IP_BYTES 4
#define PARAMS_COUNT 4
#define ARGC_FILE_ONLY 2
#define ARGC_WITH_PARAMS 7

enum ErrorCodes {
  Success = 0,
  FileError = 1,
  NotEnoughParams = 2,
  InvalidN = 3,
  MemoryError = 4,
  InvalidWeight = 5,
  InvalidFlow = 6,
};


typedef struct { // struct for flow
  int flow_id;
  unsigned char src_ip[IP_BYTES]; // stores IP address in char array
  unsigned char dest_ip[IP_BYTES];
  int total_bytes;
  float flow_duration;
  int packet_count;
  float avg_int_arr_time;
} Flow;

typedef struct { // struct for cluster
  Flow **flows;
  int count;
  int size;
} Cluster;

typedef struct {
  float WB;
  float WT;
  float WD;
  float WS;
} Weights;

typedef struct {
  char *FileName;
  int N;
  Weights weights;
  int flowsCount; // total number of flows
} Params;

// -----------------------------MACROS FOR MEMORY
// MANAGEMENT-----------------------------
// enum MemoryAction { Allocate = 0, Reallocate = 1 };
// void *ManageMemory(enum MemoryAction action, void *ptr, size_t size,
//                    const char *file, int line) {
//   void *new_ptr;
//   if (action == Allocate) {
//     new_ptr = malloc(size);
//   } else {
//     if (ptr == NULL) {
//       fprintf(stderr, "\n---MEMORY REALLOCATION FOR NULL POINTER---\n");
//       fprintf(stderr, "   File: %s, Line: %d\n", file, line);
//       fprintf(stderr, "   Note: Reallocation called with NULL pointer\n");
//     }
//     new_ptr = realloc(ptr, size); // realloc with NULL is equivalent to malloc
//   }
//   if (new_ptr == NULL) {
//     fprintf(stderr, "\n---MEMORY %s ERROR---\n",
//             action == Allocate ? "ALLOCATION" : "REALLOCATION");
//     fprintf(stderr, "   File: %s, Line: %d\n", file, line);
//     fprintf(stderr, "   Size requested: %zu bytes\n", size);
//     fprintf(stderr, "   Failed to %s memory\n\n",
//             action == Allocate ? "allocate" : "reallocate");
//     return NULL;
//   }
//   return new_ptr;
// }

// #define ALLOCATE(size) {void *ptr = malloc(size); if (ptr == NULL) return ERROR(MemoryError);}
// #define REALLOCATE(var, size) {void *ptr = realloc(var, size); if (ptr == NULL) return ERROR(MemoryError);}
#define ERROR(ErrCode) Error(ErrCode, __FILE__, __LINE__)
// -----------------------------ERRORS-----------------------

int Error(int ErrCode, char *fileName, int line) {
  fprintf(stderr, "Wrong Usage\n Usage: %s SOUBOR [N WB WT WD WS]\n %d %d \n",
          fileName, ErrCode, line);
  return ErrCode;
}
// int fileError(char *fileName, char *msg) {
//   fprintf(stderr, "File Error: %s - %s\n", fileName, msg);
//   return 1;
// }

float min(float a, float b) { return a < b ? a : b; }

int handleArgs(int argc, char *argv[], Params *params) {
//   char *fileName = argv[0];
  if (argc < ARGC_FILE_ONLY)
    return ERROR(NotEnoughParams);

  params->FileName = argv[1];
  params->N = -1;
  params->weights.WB = 1.0;
  params->weights.WT = 1.0;
  params->weights.WD = 1.0;
  params->weights.WS = 1.0;
  params->flowsCount = 0;

  if (argc > ARGC_FILE_ONLY && argc < ARGC_WITH_PARAMS)
    return ERROR(NotEnoughParams);

  if (argc == ARGC_WITH_PARAMS) {
#define PARAMS_N_INDEX 2
    params->N = atoi(argv[PARAMS_N_INDEX]);
    if (params->N <= 0) {
      return ERROR(InvalidN);
    }
    float *weights[] = {&params->weights.WB, &params->weights.WT,
                        &params->weights.WD, &params->weights.WS};
    for (int i = 1; i <= PARAMS_COUNT; i++) {
      *weights[i - 1] = atof(argv[PARAMS_N_INDEX + i]);
    }
  }
  return 0;
}
// Read flows from file into allocated memory
int readFlow(FILE *file, Flow *flow) {
// Define IP index constants for parsing
#define IP_INDEX_0 0
#define IP_INDEX_1 1
#define IP_INDEX_2 2
#define IP_INDEX_3 3
  // Parse flow data: id, src_ip, dest_ip, bytes, duration, packets,
  // interarrival_time
  unsigned int src_ips[4];
  unsigned int dest_ips[4];
  int result = fscanf(
      file, "%d %u.%u.%u.%u %u.%u.%u.%u %d %f %d %f", &flow->flow_id,
      &src_ips[IP_INDEX_0], &src_ips[IP_INDEX_1], &src_ips[IP_INDEX_2],
      &src_ips[IP_INDEX_3], &dest_ips[IP_INDEX_0], &dest_ips[IP_INDEX_1],
      &dest_ips[IP_INDEX_2], &dest_ips[IP_INDEX_3], &flow->total_bytes,
      &flow->flow_duration, &flow->packet_count, &flow->avg_int_arr_time);
  if (result == EOF) { // exit on EOF
    return ERROR(FileError);
  }
  for (int i = 0; i < IP_BYTES; i++) {
    flow->src_ip[i] = (unsigned char)src_ips[i];
    flow->dest_ip[i] = (unsigned char)dest_ips[i];
  }
  return 0;
}
// -------- DISTANCE CALCULATIONS --------

// Calculate weighted Euclidean distance between two clusters
float getAvgPacketLength(Flow flow) {
  return flow.packet_count > 0 ? (float)flow.total_bytes / flow.packet_count
                               : 0.0f;
}
float calculateDistance4Flows(Flow a, Flow b, Weights weights) {
  int b_diff = a.total_bytes - b.total_bytes;
  float t_diff = a.flow_duration - b.flow_duration;
  float avg_t_diff = a.avg_int_arr_time - b.avg_int_arr_time;
  float avg_p_length_diff = getAvgPacketLength(a) - getAvgPacketLength(b);

  return sqrtf(weights.WB * b_diff * b_diff + weights.WT * t_diff * t_diff +
               weights.WD * avg_t_diff * avg_t_diff +
               weights.WS * avg_p_length_diff * avg_p_length_diff);
}
int initClustersAndMatrix(Cluster **clusters_ptr, float **matrix_ptr,
                          Params params, FILE *file) {
  *clusters_ptr = malloc(params.flowsCount * sizeof(Cluster));
  *matrix_ptr = malloc(params.flowsCount * params.flowsCount * sizeof(float));
  Flow *flows = malloc(params.flowsCount * sizeof(Flow));
  if (*matrix_ptr == NULL || *clusters_ptr == NULL || flows == NULL)
    return ERROR(MemoryError);
  for (int i = 0; i < params.flowsCount; i++) {
    if (readFlow(file, &flows[i]) != 0)
      return ERROR(FileError);
    (*clusters_ptr)[i].flows = malloc(2 * sizeof(Flow));
    if ((*clusters_ptr)[i].flows == NULL)
      return ERROR(MemoryError);
    (*clusters_ptr)[i].flows[0] = &flows[i];
    (*clusters_ptr)[i].count = 1;
    (*matrix_ptr)[i * params.flowsCount + i] = INFINITY;
    // Calculate distances between cluster i and all previous clusters
    for (int j = 0; j < i; j++) {
      (*matrix_ptr)[i * params.flowsCount + j] =
          calculateDistance4Flows(flows[i], flows[j], params.weights);
    }
  }
  return 0;
}
// Merge cluster b into cluster a and mark b as empty
int mergeClusters(Cluster **clusters_ptr, int IDa, int IDb) {
  Cluster *a = &(*clusters_ptr)[IDa];
  Cluster *b = &(*clusters_ptr)[IDb];
  a->count += b->count; // Update cluster a count
  if (a->count > a->size) {
    a->size = a->count * 2 + 1;
    Flow **new_flows = realloc(a->flows, (a->size) * sizeof(Flow *));
    if (new_flows == NULL)
      return ERROR(MemoryError);
    a->flows = new_flows;
  }

  for (int i = 0; i < b->count; i++)
    a->flows[a->count - b->count + i] = b->flows[i];

  b->count = 0; // Mark cluster b as empty
  free(b->flows);
  b->flows = NULL;
  return 0;
}
void sortFlowsInCluster(Cluster *cluster) {
  for (int i = 0; i < cluster->count - 1; i++) {
    for (int j = 0; j < cluster->count - i - 1; j++) {
      if (cluster->flows[j]->flow_id > cluster->flows[j + 1]->flow_id) {
        Flow *temp = cluster->flows[j];
        cluster->flows[j] = cluster->flows[j + 1];
        cluster->flows[j + 1] = temp;
      }
    }
  }
}
void printClustersWithSortedFlows(Cluster *clusters_ptr, int size) {
  printf("Clusters:\n");
  int cluster_index = 0;
  // Print all clusters with flows
  for (int i = 0; i < size; i++) {
    if (clusters_ptr[i].count == 0)
      continue;

    printf("cluster %d: ", cluster_index++);
    // Sort flows in cluster if multiple flows
    if (clusters_ptr[i].count > 1)
      sortFlowsInCluster(&clusters_ptr[i]);
    // Print all flow ids in cluster
    for (int j = 0; j < clusters_ptr[i].count; j++)
      printf("%d ", clusters_ptr[i].flows[j]->flow_id);

    printf("\n");
  }
}

void freeClusters(Cluster *clusters, int size) {
  if (clusters != NULL) {
    for (int i = 0; i < size; i++) {
      if (clusters[i].flows != NULL) {
        free(clusters[i].flows);
        clusters[i].flows = NULL;
      }
    }
    free(clusters);
    clusters = NULL;
  }
}
int main(int argc, char *argv[]) {
  // char *filename;
  Params parsedParams;
  if (handleArgs(argc, argv, &parsedParams) != 0)
    return 1;

  FILE *file = fopen(parsedParams.FileName, "r");
  if (file == NULL) {
    return ERROR(FileError);
  }

  if (fscanf(file, "count=%d", &parsedParams.flowsCount) != 1 ||
      parsedParams.flowsCount <= 0) {
    fclose(file);
    return ERROR(FileError);
  }
  Cluster *clusters = NULL;
  float *distanceMatrix = NULL;
  int mSize = parsedParams.flowsCount;
  int ret =
      initClustersAndMatrix(&clusters, &distanceMatrix, parsedParams, file);
  if (ret != 0) {
    fclose(file);
    freeClusters(clusters, parsedParams.flowsCount);
    free(distanceMatrix);
    return ret;
  }
  fclose(file);
  if (parsedParams.N == -1)
    parsedParams.N = parsedParams.flowsCount; // default N = number of flows
  if (parsedParams.N == 1) {                  // `all flows into one cluster
    for (int i = 1; i < parsedParams.flowsCount; i++) {
      int ret = mergeClusters(&clusters, 0, i);
      if (ret != 0) {
        freeClusters(clusters, parsedParams.flowsCount);
        free(distanceMatrix);
        return ret;
      }
    }
    printClustersWithSortedFlows(clusters, parsedParams.flowsCount);
  } else {
    int current_clusters = parsedParams.flowsCount;
    while (current_clusters > parsedParams.N) {
      int min_posID[2] = {0, 0};
      float min_distance = INFINITY;
      for (int i = 0; i < parsedParams.flowsCount; i++) {
        if (distanceMatrix[i * mSize + i] == 0) 
          continue; // skip merged clusters
        
        for (int j = i + 1; j < mSize; j++) {
          if (distanceMatrix[j * mSize + j] == 0) 
            continue; // skip merged clusters
          
          if (distanceMatrix[i * mSize + j] < min_distance) {
            min_distance = distanceMatrix[i * mSize + j];
            min_posID[0] = i;
            min_posID[1] = j;
          }
        }
      }
      distanceMatrix[min_posID[1] * mSize + min_posID[1]] = 0;
      for (int i = 0; i < mSize; i++) 
        if (i == min_posID[0] || i == min_posID[1]) {
          continue;
        
        int a = (min_posID[0] < i) ? min_posID[0] : i;
        int b = (min_posID[0] > i) ? min_posID[0] : i;
        int c = (min_posID[1] < i) ? min_posID[1] : i;
        int d = (min_posID[1] > i) ? min_posID[1] : i;
        distanceMatrix[a * mSize + b] =
            min(distanceMatrix[a * mSize + b], distanceMatrix[c * mSize + d]);
      }
      int r = mergeClusters(&clusters, min_posID[0], min_posID[1]);
      if (r != 0) {
        freeClusters(clusters, parsedParams.flowsCount);
        free(distanceMatrix);
        return r;
      }
      current_clusters--;
    }
  }
  free(distanceMatrix);
  printClustersWithSortedFlows(clusters, parsedParams.flowsCount);
  freeClusters(clusters, parsedParams.flowsCount);
  return 0;
}
