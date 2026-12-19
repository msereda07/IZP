#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>


typedef struct { // creating structures
  int flow_id;
  int total_bytes;
  int flow_duration;
  int packet_count;
  float avg_interarrival_time;
  float avg_packet_size;
} Flow;

typedef struct {
  bool status;
  int flow_ids[2];
  double distance;
} Pair;

typedef struct {
  bool status;
  int cluster_id;
  int *cluster_flow_id;
  int cluster_flow_count;
} Cluster;

int read_input(int argc, char *argv[],
               int arguments[]) { // function to read input
  if (argc < 2) {
    printf("Enter file name.\n");
    return 0;
  } else if (argc >= 3 && argc < 7) {
    printf("Not enough arguments, working with default values\n");
  } else if (argc == 7) {
    for (int i = 0; i < 4; i++) {
      arguments[i] = atoi(argv[i + 3]);
    }
  }
  return 1;
}

int if_already_is_pair(
    Flow flow1, Flow flow2, Pair *pairs,
    int pairs_count) { // function to check, arent flows already paired
  for (int i = 0; i < pairs_count; i++) {
    if ((flow1.flow_id == pairs[i].flow_ids[0] &&
         flow2.flow_id == pairs[i].flow_ids[1]) ||
        (flow1.flow_id == pairs[i].flow_ids[1] &&
         flow2.flow_id == pairs[i].flow_ids[0])) {
      return 0;
    }
  }
  return 1;
}

double calculate_distance(
    Flow flow1, Flow flow2, Pair *pairs, int arguments[],
    int pairs_count) { // function to calculate distance between flows
  if (if_already_is_pair(flow1, flow2, pairs, pairs_count)) {
    return -1;
  } else {
    double diff1 = flow1.total_bytes - flow2.total_bytes;
    double diff2 = flow1.flow_duration - flow2.flow_duration;
    double diff3 = flow1.avg_interarrival_time - flow2.avg_interarrival_time;
    double diff4 = flow1.avg_packet_size - flow2.avg_packet_size;
    return sqrt(arguments[0] * diff1 * diff1 + arguments[1] * diff2 * diff2 +
                arguments[2] * diff3 * diff3 + arguments[3] * diff4 * diff4);
  }
}

void swap(int *a,
          int *b) { // function to swap elements(flows in function clusterizing)
  int tmp = *a;
  *a = *b;
  *b = tmp;
}

Flow *create_flows(int flow_count,
                   FILE *file) { // funcrion to create pairs of flows
  Flow *flows = malloc(sizeof(Flow) * flow_count);
  if (flows == NULL) {
    printf("pizdec");
    return NULL;
  }
  for (int i = 0; i < flow_count; i++) {
    char ip1[16], ip2[16];
    int scanf = fscanf(file, "%d %s %s %d %d %d %f", &flows[i].flow_id, ip1,
                       ip2, &flows[i].total_bytes, &flows[i].flow_duration,
                       &flows[i].packet_count, &flows[i].avg_interarrival_time);
    flows[i].avg_packet_size = flows[i].total_bytes / flows[i].packet_count;
    if (scanf != 7) {
      return NULL;
    }
  }

  for (int i = 0; i < flow_count - 1; i++) {
    for (int j = i + 1; j < flow_count; j++) {
      if (flows[i].flow_id > flows[j].flow_id) {
        Flow flows_cp = flows[i];
        flows[i] = flows[j];
        flows[j] = flows_cp;
      }
    }
  }
  return flows;
}

Pair *create_pairs(Flow *flows, int flow_count, int arguments[],
                   int pairs_count) { // funcrion to create pairs of flows
  Pair *pairs = malloc(sizeof(Flow) * pairs_count);
  if (pairs == NULL) {
    return NULL;
  }
  int current_pair = 0;
  for (int i = 0; i < flow_count; i++) {
    for (int j = i + 1; j < flow_count; j++) {
      pairs[current_pair].status = 1;
      pairs[current_pair].flow_ids[0] = flows[i].flow_id;
      pairs[current_pair].flow_ids[1] = flows[j].flow_id;
      pairs[current_pair].distance =
          calculate_distance(flows[i], flows[j], pairs, arguments, pairs_count);
      current_pair++;
    }
  }
  return pairs;
}

Cluster *create_clusters(Flow *flows,
                         int cluster_count) { // funcrion to create clusters
  Cluster *clusters = malloc(sizeof(Cluster) * cluster_count);
  for (int i = 0; i < cluster_count; i++) {
    clusters[i].status = 1;
    clusters[i].cluster_id = i;
    clusters[i].cluster_flow_count = 0;
    clusters[i].cluster_flow_id = malloc(sizeof(int));
    clusters[i].cluster_flow_id[0] = flows[i].flow_id;
    clusters[i].cluster_flow_count++;
  }
  return clusters;
}

void clusterize(Pair *pairs, Cluster *clusters, int pairs_count, int N,
                int *cluster_count) {
  while (*cluster_count > N) { // condition of continuing function
    double min_distance = pairs[0].distance;
    int min_i = 0;
    for (int i = 1; i < pairs_count; i++) { // finding minimal distance
      if (pairs[i].distance < min_distance && pairs[i].status == 1) {
        min_distance = pairs[i].distance;
        min_i = i;
      }
    }
    pairs[min_i].status = 0;
    int pair_flow1_id = pairs[min_i].flow_ids[0];
    int pair_flow2_id = pairs[min_i].flow_ids[1];

    int cluster1_id = -1;
    int cluster2_id = -1;
    for (int i = 0; i < *cluster_count; i++) { // finding needed clusters
      for (int j = 0; j < clusters[i].cluster_flow_count; j++) {
        if (clusters[i].cluster_flow_id[j] == pair_flow1_id)
          cluster1_id = clusters[i].cluster_id;
        if (clusters[i].cluster_flow_id[j] == pair_flow2_id)
          cluster2_id = clusters[i].cluster_id;
      }
    }
    if (cluster1_id != -1 && cluster2_id != -1 && cluster1_id != cluster2_id) {
      for (int i = 0; i < clusters[cluster2_id].cluster_flow_count;
           i++) { // transfering flows from one cluster to another
        clusters[cluster1_id].cluster_flow_count++;
        clusters[cluster1_id].cluster_flow_id =
            realloc(clusters[cluster1_id].cluster_flow_id,
                    sizeof(int) * clusters[cluster1_id].cluster_flow_count);
        clusters[cluster1_id]
            .cluster_flow_id[clusters[cluster1_id].cluster_flow_count - 1] =
            clusters[cluster2_id].cluster_flow_id[i];
      }
      clusters[cluster2_id].status = 0;
      for (int i = cluster2_id; i < *cluster_count;
           i++) { //"deleting" used cluster
        clusters[i].cluster_id--;
      }
      for (int i = cluster2_id; i + 1 < *cluster_count; i++) {
        clusters[i] = clusters[i + 1];
      }
      (*cluster_count)--;
      clusters[*cluster_count].status = 0;
    }
  }
  for (int i = 0; i < *cluster_count; i++) { // putting flows in numerical order
    for (int j = 0; j < clusters[i].cluster_flow_count - 1; j++) {
      for (int q = j + 1; q < clusters[i].cluster_flow_count; q++) {
        if (clusters[i].cluster_flow_id[j] > clusters[i].cluster_flow_id[q]) {
          swap(&clusters[i].cluster_flow_id[j],
               &clusters[i].cluster_flow_id[q]);
        }
      }
    }
  }
  printf("Clusters:\n"); // outputing clusters
  for (int i = 0; i < *cluster_count; i++) {
    if (clusters[i].status == 1) {
      printf("cluster %d:", clusters[i].cluster_id);
      for (int j = 0; j < clusters[i].cluster_flow_count; j++) {
        printf(" %d", clusters[i].cluster_flow_id[j]);
      }
      printf("\n");
    }
  }
}

int main(int argc, char *argv[]) {
  int arguments[4] = {1, 1, 1, 1}; // initializing needed variables
  int N;
  int flow_count;

  if (read_input(argc, argv, arguments)) {
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
      printf("Couldn't open file with flows.");
      return -1;
    }
    N = atoi(argv[2]);
    int a = fscanf(file, "count=%d\n", &flow_count);
    if (a != 1) {
      return -1;
    }
    int cluster_count = flow_count;

    int pairs_count = flow_count * (flow_count - 1) / 2;

    // opening memory for structures

    // printf("HUY");
    Flow *flows = NULL;
    flows = create_flows(flow_count, file); // initializing all the structures
    if (flows == NULL) {
      printf("Structure flows failed to be alocated");
      return -1;
    }
    // for(int i = 0; i < flow_count; i++){
    //     printf("Flow: %d\n", flows[i].flow_id);
    // }
    Pair *pairs = NULL;
    pairs = create_pairs(flows, flow_count, arguments, pairs_count);
    if (pairs == NULL) {
      printf("Structure pairs failed to be alocated");
      return -1;
    }
    // for(int i = 0; i < pairs_count; i++){
    //     printf("Pair %d:", i+1);
    //     for(int j = 0; j < 2; j++){
    //         printf(" %d", pairs[i].flow_ids[j]);
    //     }
    //     printf(", distance=%f", pairs[i].distance);
    //     printf("\n");
    // }
    // printf("Cluster count before %d\n", cluster_count);
    Cluster *clusters = NULL;
    clusters = create_clusters(flows, cluster_count);
    if (pairs == NULL) {
      printf("Structure pairs failed to be alocated");
    }
    // printf("Cluster count after %d\n", cluster_count);
    // for(int i = 0; i < cluster_count; i++){
    //     printf("Cluster %d:", clusters[i].cluster_id);
    //     for(int j = 0; j < clusters[i].cluster_flow_count; j++){
    //         printf(" %d", clusters[i].cluster_flow_id[j]);
    //     }
    //     printf("\n");
    // }

    clusterize(pairs, clusters, pairs_count, N, &cluster_count);

    if (pairs != NULL) {
      printf("HUYnachalo");
      free(pairs);
      printf("HUYkonec");
    }
    if (flows != NULL) {
      printf("HUYnachalo");
      free(flows);
      printf("HUYkonec\n");
    }
    printf("Cluster count is %d", cluster_count);
    for (int i = 0; i < cluster_count + 1; i++) {
      if (clusters[i].cluster_flow_id != NULL) {
        printf("HUYnachalo12121\n");
        free(clusters[i].cluster_flow_id);
        printf("HUYkonec12121\n");
      }
    }
    if (clusters != NULL) {
      printf("HUYnachalo");
      free(clusters); // closing structures and file
      printf("HUYkonec");
    }
    fclose(file);
    printf("3");
  }
  return 0;
}