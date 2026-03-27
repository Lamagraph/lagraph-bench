#include <stdio.h>
#include <stdlib.h>
// #include <time.h>

#include <linux/time.h>
#include <suitesparse/GraphBLAS.h>
#include <suitesparse/LAGraph.h>
#include <suitesparse/LAGraphX.h>

double get_time_seconds() {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return ts.tv_sec + ts.tv_nsec * 1e-9;
}

// double get_

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <matrix.mtx> [source_vertex] [runs_count]\n",
            argv[0]);
    return 1;
  }

  char *matrix_file = argv[1];
  GrB_Index source = (argc >= 3) ? atoll(argv[2]) : 0;
  int RUNS_COUNT = (argc >= 4) ? atoi(argv[3]) : 20;

  LAGraph_Init(NULL);

  GrB_Matrix A = NULL;
  FILE *f = fopen(matrix_file, "r");
  if (!f) {
    fprintf(stderr, "Error: cannot open file %s\n", matrix_file);
    LAGraph_Finalize(NULL);
    return 1;
  }

  double t0 = get_time_seconds();
  LAGraph_MMRead(&A, f, NULL);
  fclose(f);
  double t1 = get_time_seconds();

  GrB_Index nrows, ncols, nvals;
  GrB_Matrix_nrows(&nrows, A);
  GrB_Matrix_ncols(&ncols, A);
  GrB_Matrix_nvals(&nvals, A);

  printf("Matrix: %s\n", matrix_file);
  printf("Rows: %zu, Cols: %zu, NNZ: %zu\n", nrows, ncols, nvals);
  printf("Load time: %.3f s\n", t1 - t0);

  LAGraph_Graph G = NULL;
  LAGraph_New(&G, &A, LAGraph_ADJACENCY_UNDIRECTED, NULL);

  GrB_Vector level = NULL;
  GrB_Vector parent = NULL;

  double results[RUNS_COUNT];

  for (int i = 0; i < RUNS_COUNT; i++) {
    t0 = get_time_seconds();
    LAGr_BreadthFirstSearch(&level, &parent, G, source, NULL);
    t1 = get_time_seconds();
    results[i] = t1 - t0;
  }

  printf("BFS time: %.5f s\n", t1 - t0);

  LAGraph_Delete(&G, NULL);
  GrB_Matrix_free(&A);

  LAGraph_Finalize(NULL);

  return 0;
}
