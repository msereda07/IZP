#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int id;
  double total_bytes;
  double flow_duration;
  double avg_interarrival_time;
  double avg_packet_len;
} Flow;

typedef struct {
  int *flow_id;
  int count;
  int min_id;
} Cluster;

double get_distance(Flow *A, Flow *B, double wb, double wt, double wd,
                    double ws);
Flow *read_file(char *filename, int *count_t);
Cluster *make_clusters(int n);
void close_pair(Cluster *clusters, int count, Flow *flows, double wb, double wt,
                double wd, double ws, int *result_i, int *result_j);
void group_clusters(Cluster *clusters, int *count, int cl_1, int cl_2);
void sort_clusters(Cluster *clusters, int count, Flow *flows);
void print_clusters(Cluster *clusters, int count, Flow *flows);
void free_all(Cluster *clusters, int count, Flow *flows);

double get_distance(Flow *A, Flow *B, double wb, double wt, double wd,
                    double ws) {
  double db = A->total_bytes - B->total_bytes;
  double dt = A->flow_duration - B->flow_duration;
  double dd = A->avg_interarrival_time - B->avg_interarrival_time;
  double ds = A->avg_packet_len - B->avg_packet_len;
  double sum =
      (wb * db * db) + (wt * dt * dt) + (wd * dd * dd) + (ws * ds * ds);
  return sqrt(sum);
}

int compare_flows(const void *a, const void *b) {
  Flow *f1 = (Flow *)a;
  Flow *f2 = (Flow *)b;
  return (f1->id - f2->id);
}

Flow *read_file(char *filename, int *count_t) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printf("Error: can't open file %s\n", filename);
    return NULL;
  }
  int n = 0;
  if (fscanf(file, "count=%d", &n) != 1) {
    fprintf(stderr, "Error: file format\n");
    fclose(file);
    return NULL;
  }
  if (n <= 0) {
    printf("Error: invalid flow count %d\n", n);
    fclose(file);
    return NULL;
  }
  *count_t = n;
  Flow *flows = malloc(*count_t * sizeof(Flow));
  if (flows == NULL) {
    printf("Error: memory allocation\n");
    fclose(file);
    return NULL;
  }
  char x[50], y[50];
  int packets;
  for (int i = 0; i < n; i++) {
     if(fscanf(file,"%d %s %s %lf %lf %d %lf",
              &flows[i].id, x, y,
              &flows[i].total_bytes,
              &flows[i].flow_duration,
              &packets,
              &flows[i].avg_interarrival_time) !=7){
                printf("Error: reading flow data at line %d\n", i+2);
                free (flows);
                fclose (file);
                return NULL;
              }
      if (flows[i].id <= 0 || flows[i].total_bytes < 0 || flows[i].flow_duration < 0 || flows[i].avg_interarrival_time < 0) {
          printf("Error: invalid flow data at line %d\n", i+2);
          free(flows);
          fclose(file);
          return NULL;
      }
      if (packets > 0){
          flows[i].avg_packet_len = flows[i].total_bytes/packets;
        } 
        else{
              flows[i].avg_packet_len = 0;
        }
      }
      
      // Check for extra lines
      char dummy[10];
      if (fscanf(file, "%9s", dummy) == 1) {
          printf("Error: extra data after %d flows\n", n);
          free(flows);
          fclose(file);
          return NULL;
      }

      // Sort flows by ID
      qsort(flows, n, sizeof(Flow), compare_flows);

      // Check for duplicates
      for (int i = 0; i < n - 1; i++) {
          if (flows[i].id == flows[i+1].id) {
              printf("Error: duplicate flow id %d\n", flows[i].id);
              free(flows);
              fclose(file);
              return NULL;
          }
      }fclose(file);
  return flows;
}
Cluster *make_clusters(int n) {
  Cluster *clusters = malloc(n * sizeof(Cluster));
  if (clusters == NULL) {
    return NULL;
  }
  for (int i = 0; i < n; i++) {
    clusters[i].count = 1;
    clusters[i].flow_id = malloc(1 * sizeof(int));
    if (clusters[i].flow_id) {
      clusters[i].flow_id[0] = i;
    }
  }
  return clusters;
}
void close_pair(Cluster *clusters, int count, Flow *flows, double wb, double wt,
                double wd, double ws, int *result_i, int *result_j) {
  double min_distance = 1e30;
  *result_i = -1;
  *result_j = -1;
  for (int i = 0; i < count; i++) {
    for (int j = i + 1; j < count; j++) {
      double distance_pair = 1e30;
      for (int x = 0; x < clusters[i].count; x++) {
        int id_x = clusters[i].flow_id[x];
        for (int y = 0; y < clusters[j].count; y++) {
          int id_y = clusters[j].flow_id[y];
          double dis = get_distance(&flows[id_x], &flows[id_y], wb, wt, wd, ws);
          if (dis < distance_pair) {
            distance_pair = dis;
          }
        }
      }
      if (distance_pair < min_distance) {
        min_distance = distance_pair;
        *result_i = i;
        *result_j = j;
      }
    }
  }
}
void group_clusters(Cluster *clusters, int *count, int cl_1, int cl_2) {
  int new_len = clusters[cl_1].count + clusters[cl_2].count;
  int *new_memory = realloc(clusters[cl_1].flow_id, new_len * sizeof(int));
  if (new_memory == NULL) {
    return;
  }
  clusters[cl_1].flow_id = new_memory;
  for (int i = 0; i < clusters[cl_2].count; i++) {
    clusters[cl_1].flow_id[clusters[cl_1].count + i] =
        clusters[cl_2].flow_id[i];
  }
  clusters[cl_1].count = new_len;
  free(clusters[cl_2].flow_id);
  int total_count = *count;
  for (int i = cl_2; i < total_count - 1; i++) {
    clusters[i] = clusters[i + 1];
  }
  (*count)--;
}

void sort_clusters(Cluster *clusters, int count, Flow *flows) {
  for (int i = 0; i < count; i++) {
    for (int x = 0; x < clusters[i].count - 1; x++) {
      for (int y = 0; y < clusters[i].count - 1 - x; y++) {
        int idx1 = clusters[i].flow_id[y];
        int idx2 = clusters[i].flow_id[y + 1];
        if (flows[idx1].id > flows[idx2].id) {
          int swap = clusters[i].flow_id[y];
          clusters[i].flow_id[y] = clusters[i].flow_id[y + 1];
          clusters[i].flow_id[y + 1] = swap;
        }
      }
    }
  }
  for (int i = 0; i < count - 1; i++) {
    for (int j = 0; j < count - 1 - i; j++) {
      int idx1 = clusters[j].flow_id[0];
      int idx2 = clusters[j + 1].flow_id[0];
      if (flows[idx1].id > flows[idx2].id) {
        Cluster swap = clusters[j];
        clusters[j] = clusters[j + 1];
        clusters[j + 1] = swap;
      }
    }
  }
}

void print_clusters(Cluster *clusters, int count, Flow *flows) {
  printf("Clusters:\n");
  for (int i = 0; i < count; i++) {
    printf("cluster %d:", i);
    for (int j = 0; j < clusters[i].count; j++) {
      int idx = clusters[i].flow_id[j];
      printf(" %d", flows[idx].id);
    }
    printf("\n");
  }
}

void free_all(Cluster *clusters, int count, Flow *flows) {
  for (int i = 0; i < count; i++) {
    free(clusters[i].flow_id);
  }
  free(clusters);
  free(flows);
}
int main(int argc, char *argv[]) {
  if (argc != 2 && argc != 7) {
    printf("Usage: %s ./flows SOUBOR[N WB WT WD WS]\n",argv[0]);
    return 1;
  }
  int count = 0;
  Flow *flows = read_file(argv[1], &count);
  if (flows == NULL) {
    return 1;
  }
  int final_c = count;
  double wb = 1, wt = 1, wd = 1, ws = 1;
  if (argc == 7) {
    final_c = atoi(argv[2]);
    wb = atof(argv[3]);
    wt = atof(argv[4]);
    wd = atof(argv[5]);
    ws = atof(argv[6]);

    if (final_c <= 0) {
        printf("Error: invalid cluster count %d\n", final_c);
        free(flows);
        return 1;
    }
    if (final_c > count) {
        printf("Error: cluster count %d > flow count %d\n", final_c, count);
        free(flows);
        return 1;
    }
  }
  Cluster *clusters = make_clusters(count);
  if (clusters == NULL) {
    free(flows);
    return 1;
  }
  int new_count = count;
  if (final_c < count) {
    while (new_count > final_c) {
      int result_i = -1;
      int result_j = -1;
      close_pair(clusters, new_count, flows, wb, wt, wd, ws, &result_i,
                 &result_j);
      if (result_i != -1) {
        group_clusters(clusters, &new_count, result_i, result_j);
      } else {
        break;
      }
    }
  }
  sort_clusters(clusters, new_count, flows);
  print_clusters(clusters, new_count, flows);
  free_all(clusters, new_count, flows);
  return 0;
}
