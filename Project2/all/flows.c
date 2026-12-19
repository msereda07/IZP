/*
IZP 2025/26 proj2: Flows clustering
@author: msereda07(xseredm00)
@version: 2.2(single linkage with cache)
@date: 2025-12-05
*/
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// -----------------------------DEFINES----------------------
#define IP_BYTES 4
#define PARAMS_COUNT 4
#define ARGC_FILE_ONLY 2
#define ARGC_WITH_PARAMS 7

// -----------------------------STRUCTS----------------------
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
  int count;            // number of flows in cluster
  int size;             // allocated size of flows array
  int minDistClusterId; // ID of cluster with minimum distance
  int minFlowId;        // ID of flow with minimum distance
} Cluster;

typedef struct {
  float WB;
  float WT;
  float WD;
  float WS;
} Weights; // struct for weights

typedef struct {
  char *FileName;  // name of file
  int N;           // number of clusters
  Weights weights; // weights
  int flowsCount;  // total number of flows
} Params;

// -----------------------------ERRORS-----------------------
enum ErrorCodes {
  Success = 0,
  FileError = 1,
  NotEnoughParams = 2,
  InvalidN = 3,
  MemoryError = 4,
  InvalidWeight = 5,
  InvalidFlow = 6,
};
// display error message and return error code
int error(int ErrCode, char *fileName, int line) {
  switch (ErrCode) {
  case FileError:
    fprintf(stderr, "File Error\n");
    break;
  case NotEnoughParams:
    fprintf(stderr, "Not Enough Params\n");
    fprintf(stderr, "Usage: %s <filename> <N> <WB> <WT> <WD> <WS>\n", fileName);
    break;
  case InvalidN:
    fprintf(stderr, "Invalid N\n");
    break;
  case MemoryError:
    fprintf(stderr, "Memory Error at %s:%d\n", fileName, line);
    break;
  case InvalidWeight:
    fprintf(stderr, "Invalid Weight\n");
    break;
  case InvalidFlow:
    fprintf(stderr, "Invalid Flow\n");
    break;
  default:
    fprintf(stderr, "Unknown Error\n");
    break;
  }
  return ErrCode;
}

#define ERROR(ErrCode) error(ErrCode, __FILE__, __LINE__)
#define ERROR_ARGS(ErrCode, fileName) error(ErrCode, fileName, __LINE__)

// -----------------------------ARGUMENTS----------------------
// read arguments from command line into params struct
int handleArgs(int argc, char *argv[], Params *params) {
  if (argc < ARGC_FILE_ONLY) {
    return ERROR_ARGS(NotEnoughParams, argv[0]);
  }

  params->FileName = argv[1];
  params->N = -1; // set N to -1 to indicate that it needs to be set later
  Weights weights = {1.0, 1.0, 1.0, 1.0}; // default weights

  if (argc > ARGC_FILE_ONLY && argc < ARGC_WITH_PARAMS) {
    return ERROR_ARGS(NotEnoughParams, argv[0]);
  }

  // parse params if all set
  if (argc == ARGC_WITH_PARAMS) {
    params->N = atoi(argv[2]);
    if (params->N <= 0) {
      return ERROR(InvalidN);
    }
    weights.WB = atof(argv[3]);
    weights.WT = atof(argv[4]);
    weights.WD = atof(argv[5]);
    weights.WS = atof(argv[6]);
    if (weights.WB < 0 || weights.WT < 0 || weights.WD < 0 || weights.WS < 0) {
      return ERROR(InvalidWeight);
    }
  }
  params->weights = weights;
  return 0;
}
// -----------------------------FILE READING----------------------
// read flows count from file into integer
int readFlowsCount(FILE *file, int *flowsCount) {
  if (fscanf(file, "count=%d", flowsCount) != 1) {
    return ERROR(FileError);
  }
  if (*flowsCount <= 0) {
    return ERROR(InvalidFlow);
  }
  return 0;
}
// read flow from file into flow struct
int readFlow(FILE *file, Flow *flow) {
  // reading ip into int and then into char array
  //  (had problems with reading ip as char array)
  unsigned int src_ips[IP_BYTES];
  unsigned int dest_ips[IP_BYTES];
  int result = fscanf(file, "%d %u.%u.%u.%u %u.%u.%u.%u %d %f %d %f",
                      &flow->flow_id, &src_ips[0], &src_ips[1], &src_ips[2],
                      &src_ips[3], &dest_ips[0], &dest_ips[1], &dest_ips[2],
                      &dest_ips[3], &flow->total_bytes, &flow->flow_duration,
                      &flow->packet_count, &flow->avg_int_arr_time);
  #define EXPECTED_FIELDS 13
  if (result != EXPECTED_FIELDS) {
    return ERROR(FileError);
  }
  // check for invalid IP values
  #define MAX_IP_VALUE 255
  for (int i = 0; i < IP_BYTES; i++) {
    if (src_ips[i] > MAX_IP_VALUE || dest_ips[i] > MAX_IP_VALUE) {
      return ERROR(FileError);   
    }
  }
  //check for negative values
  if (flow->total_bytes < 0 || flow->flow_duration < 0 ||
      flow->packet_count < 0 || flow->avg_int_arr_time < 0) {
    return ERROR(InvalidFlow);
  }
  for (int i = 0; i < IP_BYTES; i++) { // convert int to char
    flow->src_ip[i] = (unsigned char)src_ips[i];
    flow->dest_ip[i] = (unsigned char)dest_ips[i];
  }
  return 0;
}
// -----------------------------DISTANCE CALCULATION----------------------
// calculate average packet length
float getAvgPacketLength(Flow flow) {
  if (flow.packet_count == 0)
    return 0.0f; // cant divide by 0
  return flow.total_bytes * 1.0f /
         flow.packet_count; // multiply by 1.0f to get float
}
// calculate weighted euclidean distance between two flows
float calcDist4Flows(Flow a, Flow b, Weights weights) {
  // calculate differences
  float db = a.total_bytes - b.total_bytes;
  float dt = a.flow_duration - b.flow_duration;
  float daiat = a.avg_int_arr_time - b.avg_int_arr_time;
  float dapl = getAvgPacketLength(a) - getAvgPacketLength(b);
  // calculate distance
  return sqrtf(weights.WB * db * db + weights.WT * dt * dt +
               weights.WD * daiat * daiat + weights.WS * dapl * dapl);
}
// -----------------------------HELPERS----------------------

// helper function to find minimum of two floats
float min(float a, float b) { return a < b ? a : b; }
// Helper function to access distance matrix symmetrically (upper triangle)
float getDistance(float *matrix, int i, int j, int size) {
  if (i == j)
    return INFINITY; // distance to itself is infinity
  if (i > j) {       // ensure i < j for correct matrix access
    int t = i;
    i = j;
    j = t;
  }
  return matrix[(size_t)i * size + j];
}
// Helper function to set distance in matrix symmetrically
void setDistance(float *matrix, int i, int j, int size, float value) {
  if (i > j) { // ensure i < j for correct matrix access
    int t = i;
    i = j;
    j = t;
  }
  matrix[(size_t)i * size + j] = value;
}
// Helper: fill distance matrix for cluster i and check for duplicates
int fillDistanceMatrix(Cluster *clusters, Flow *flows, float *matrix, int i,
                       Params *params) {
  int fc = params->flowsCount;
  matrix[(size_t)i * fc + i] = INFINITY;
  for (int j = 0; j < i; j++) {
    // Check for duplicate flow_id
    if (flows[i].flow_id == flows[j].flow_id) {
      return ERROR(InvalidFlow);
    }
    float dist = calcDist4Flows(flows[i], flows[j], params->weights);
    setDistance(matrix, i, j, fc, dist);
    if (dist < getDistance(matrix, i, clusters[i].minDistClusterId, fc))
      clusters[i].minDistClusterId = j;
  }
  return 0;
}
// Helper function to free clusters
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
void freeAll(Cluster *clusters, int fc, float *matrix, Flow *flows) {
  if (clusters != NULL) {
    freeClusters(clusters, fc);
  }
  if (matrix != NULL) {
    free(matrix);
  }
  if (flows != NULL) {
    free(flows);
  }
}

// -----------------------------INITIALIZATION----------------------
// initialize clusters and matrix
int init(Cluster **clusters_ptr, float **matrix_ptr, Flow **flows_ptr,
         Params *params) {
  FILE *file = fopen(params->FileName, "r");
  if (file == NULL)
    return ERROR(FileError);

  int fc; // flows count
  if (readFlowsCount(file, &fc) != 0) {
    fclose(file);
    return ERROR(FileError);
  }
  params->flowsCount = fc;
  
  // Validate N is not greater than flowsCount
  if (params->N > fc) {
    fclose(file);
    return ERROR(InvalidN);
  }
  if (params->N == -1)
    params->N = fc;

  // Allocate memory for all structures
  *clusters_ptr = malloc(fc * sizeof(Cluster));
  *matrix_ptr = malloc((size_t)fc * fc * sizeof(float));
  *flows_ptr = malloc(fc * sizeof(Flow));

  if (*clusters_ptr == NULL || *matrix_ptr == NULL || *flows_ptr == NULL) {
    freeAll(*clusters_ptr, fc, *matrix_ptr, *flows_ptr);
    fclose(file);
    return ERROR(MemoryError);
  }

  for (int i = 0; i < fc; i++) {
    if (readFlow(file, &(*flows_ptr)[i]) != 0) {
      freeAll(*clusters_ptr, fc, *matrix_ptr, *flows_ptr);
      fclose(file);
      return ERROR(FileError);
    }
    // assign flow to cluster
    (*clusters_ptr)[i].count = 1;
    (*clusters_ptr)[i].minDistClusterId = 0;
    (*clusters_ptr)[i].size = 2;
    (*clusters_ptr)[i].flows = malloc((*clusters_ptr)[i].size * sizeof(Flow *));
    if ((*clusters_ptr)[i].flows == NULL) {
      freeAll(*clusters_ptr, fc, *matrix_ptr, *flows_ptr);
      fclose(file);
      return ERROR(MemoryError);
    }
    (*clusters_ptr)[i].flows[0] = &(*flows_ptr)[i];
    (*clusters_ptr)[i].minFlowId = (*flows_ptr)[i].flow_id;

    // Fill distance matrix, update minDistClusterId, and check duplicates
    int result = fillDistanceMatrix(*clusters_ptr, *flows_ptr, *matrix_ptr, i, params);
    if (result != 0) {
      freeAll(*clusters_ptr, fc, *matrix_ptr, *flows_ptr);
      fclose(file);
      return result;
    }
  }
  
  // Check for extra data after declared count
  int dummy;
  if (fscanf(file, "%d", &dummy) != EOF) {
    freeAll(*clusters_ptr, fc, *matrix_ptr, *flows_ptr);
    fclose(file);
    return ERROR(FileError);
  }
  
  fclose(file);
  return 0;
}
//-----------------------------SORTING----------------------
// sort flows in cluster using insertion sort (efficient for small arrays)
void sortFlowsInCluster(Cluster *cluster) {
  for (int i = 1; i < cluster->count; i++) {
    Flow *key = cluster->flows[i];
    int j = i - 1;
    while (j >= 0 && cluster->flows[j]->flow_id > key->flow_id) {
      cluster->flows[j + 1] = cluster->flows[j];
      j--;
    }
    cluster->flows[j + 1] = key;
  }
}
// Custom sorting for clusters by minimum flow ID (insertion sort)
void sortClustersByMinFlowId(Cluster **clusters_ptr, int n) {
  for (int i = 1; i < n; i++) {
    Cluster *key = clusters_ptr[i];
    int j = i - 1;
    while (j >= 0 && clusters_ptr[j]->minFlowId > key->minFlowId) {
      clusters_ptr[j + 1] = clusters_ptr[j];
      j--;
    }
    clusters_ptr[j + 1] = key;
  }
}

//-----------------------------OUTPUT----------------------
// print clusters with sorted flows
int printClustersWithSort(Cluster *clusters_ptr, int fc, int size) {
  printf("Clusters:\n");

  // create array without empty clusters
  Cluster **active_clusters = malloc(size * sizeof(Cluster *));
  if (active_clusters == NULL) {
    return ERROR(MemoryError);
  }
  int idx = 0;
  for (int i = 0; i < fc; i++) {
    if (clusters_ptr[i].count > 0) {
      active_clusters[idx++] = &clusters_ptr[i];
    }
  }

  sortClustersByMinFlowId(active_clusters, size);

  // print sorted clusters
  for (int i = 0; i < size; i++) {
    printf("cluster %d: ", i);

    if (active_clusters[i]->count > 1)
      sortFlowsInCluster(active_clusters[i]);

    // print sorted flows
    for (int j = 0; j < active_clusters[i]->count; j++)
      printf("%d ", active_clusters[i]->flows[j]->flow_id);

    printf("\n");
  }

  free(active_clusters);
  return 0;
}

//-----------------------------CLUSTERING----------------------
// Find the pair of clusters with minimum distance using cache
int findMinPairinCache(Cluster *clusters, float *distMatrix, int mSize,
                       int *min_posID) {
  min_posID[0] = -1;
  min_posID[1] = -1;
  float min_distance = INFINITY;
  // find min distance to minid for every cluster
  for (int i = 0; i < mSize; i++) {
    if (clusters[i].count == 0 || clusters[i].minDistClusterId == -1)
      continue; // skip empty clusters
    float d = getDistance(distMatrix, i, clusters[i].minDistClusterId, mSize);
    if (d < min_distance) {
      min_distance = d;
      min_posID[0] = i;
      min_posID[1] = clusters[i].minDistClusterId;
    }
  }
  return (min_posID[0] == -1) ? -1 : 0;
}
// merge two clusters
int mergeClusters(Cluster **clusters_ptr, int IDa, int IDb) {
  if (IDa == IDb)
    return 0; // nothing to do here
  // get clusters
  Cluster *a = &(*clusters_ptr)[IDa];
  Cluster *b = &(*clusters_ptr)[IDb];

  a->count += b->count;
  // allocate memory for flows if needed
  if (a->count > a->size) {
    a->size = a->count * 2 + 1;
    Flow **new_flows = realloc(a->flows, (a->size) * sizeof(Flow *));
    if (new_flows == NULL)
      return ERROR(MemoryError); // failed to reallocate memory
    a->flows = new_flows;
  }
  // add flows from b to a
  for (int i = 0; i < b->count; i++) {
    a->flows[a->count - b->count + i] = b->flows[i];
    // update minFlowId(important for sorting)
    if (a->flows[a->count - b->count + i]->flow_id < a->minFlowId)
      a->minFlowId = a->flows[a->count - b->count + i]->flow_id;
  }
  // clear b
  b->count = 0;
  free(b->flows);
  b->flows = NULL;
  return 0;
}

// Update distances after merging using Single Linkage
void updateDistanceMatrix(Cluster *clusters, float *distMatrix, int mSize,
                          int IDa, int IDb) {
  // update distances to IDa for all clusters as min distance
  for (int IDi = 0; IDi < mSize; IDi++) {
    if (clusters[IDi].count == 0 || IDi == IDa || IDi == IDb)
      continue;
    float d_ak = getDistance(distMatrix, IDa, IDi, mSize);
    float d_bk = getDistance(distMatrix, IDb, IDi, mSize);
    setDistance(distMatrix, IDa, IDi, mSize, min(d_ak, d_bk));
  }
}

// Update minids for other clusters after merge
void updateMinids(Cluster *clusters, float *distMatrix, int mSize, int IDa,
                  int IDb) {
  // Reset minid for cluster IDa
  clusters[IDa].minDistClusterId = -1;
  float minDist = INFINITY;

  for (int IDi = 0; IDi < mSize; IDi++) {
    if (clusters[IDi].count == 0 || IDi == IDa)
      continue; // Skip inactive clusters and cluster IDa itself

    // Update minid for IDa
    float d = getDistance(distMatrix, IDa, IDi, mSize);
    if (d < minDist) {
      minDist = d;
      clusters[IDa].minDistClusterId = IDi;
    }

    if (clusters[IDi].minDistClusterId == IDb ||
        clusters[IDi].minDistClusterId == -1) {
      // If IDi pointed to IDb (which no longer exists) or has invalid minid
      //  Must rescan all clusters to find new nearest neighbor

      // reset minid for cluster IDi
      clusters[IDi].minDistClusterId = -1;
      float minD = INFINITY;
      // find new minid for cluster IDi
      for (int IDj = 0; IDj < mSize; IDj++) {
        if (clusters[IDj].count == 0 || IDj == IDi)
          continue; // skip inactive clusters and cluster IDi itself
        // update minid for IDi
        float d = getDistance(distMatrix, IDi, IDj, mSize);
        if (d < minD) {
          minD = d;
          clusters[IDi].minDistClusterId = IDj;
        }
      }
    } else {
      // IDi has a valid minid, but check if IDa is now closer
      float d_to_a = getDistance(distMatrix, IDi, IDa, mSize);
      float d_to_current =
          getDistance(distMatrix, IDi, clusters[IDi].minDistClusterId, mSize);
      if (d_to_a < d_to_current)
        clusters[IDi].minDistClusterId = IDa;
    }
  }
}
//-----------------------------MAIN----------------------
int main(int argc, char *argv[]) {
  int result = 0;
  Params parsedParams;
  if ((result = handleArgs(argc, argv, &parsedParams)) != 0)
    return result;

  Cluster *clusters = NULL;
  float *distanceMatrix = NULL;
  Flow *flows = NULL;

  if ((result = init(&clusters, &distanceMatrix, &flows, &parsedParams)) != 0) {
    return result;
  }

  int fc = parsedParams.flowsCount;
  int current_clusters = parsedParams.flowsCount;
  while (current_clusters > parsedParams.N) {
    // 1. Find min from cache
    int mCid[2]; // min distance clusters IDs
    if (findMinPairinCache(clusters, distanceMatrix, fc, mCid) == -1)
      break; // No more clusters to merge
    int IDa = mCid[0];
    int IDb = mCid[1];

    // 2. Merge clusters
    if ((result = mergeClusters(&clusters, IDa, IDb)) != 0) {
      freeAll(clusters, fc, distanceMatrix, flows);
      return result; // error during merge
    }
    current_clusters--;

    // 3. Update distances
    updateDistanceMatrix(clusters, distanceMatrix, fc, IDa, IDb);

    // 4. Update minids
    updateMinids(clusters, distanceMatrix, fc, IDa, IDb);
  }

  if ((result = printClustersWithSort(clusters, fc, parsedParams.N)) != 0) {
    freeAll(clusters, fc, distanceMatrix, flows);
    return result;
  }
  freeAll(clusters, fc, distanceMatrix, flows);
  return 0;
}
