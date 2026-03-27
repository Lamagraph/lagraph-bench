#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <suitesparse/LAGraph.h>
#include <suitesparse/LAGraphX.h>
#include <suitesparse/GraphBLAS.h>

double get_time_seconds() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <matrix.mtx> [source_vertex]\n", argv[0]);
        return 1;
    }

    char *matrix_file = argv[1];
    GrB_Index source = (argc >= 3) ? atoll(argv[2]) : 0;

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

    GrB_Vector path_length = NULL;
    GrB_Scalar Delta = NULL;

    GrB_Scalar_new(&Delta, GrB_FP64);
    GrB_Scalar_setElement(Delta, 1.0);

    t0 = get_time_seconds();
    LAGr_SingleSourceShortestPath(&path_length, G, source, Delta, NULL);
    t1 = get_time_seconds();

    GrB_Index npaths;
    GrB_Vector_nvals(&npaths, path_length);

    printf("Source: %zu\n", (size_t)source);
    printf("Vertices reached: %zu\n", npaths);
    printf("SSSP time: %.3f s\n", t1 - t0);

    GrB_Vector_free(&path_length);
    GrB_Scalar_free(&Delta);

    LAGraph_Delete(&G, NULL);
    GrB_Matrix_free(&A);

    LAGraph_Finalize(NULL);

    return 0;
}
