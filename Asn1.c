#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

#define MAX(a, b) ((a - b) > (0) ? (a) : (b))

double *allocMatZeros(const int N)
{
    double *c = (double *)calloc(N * N, sizeof(double));
    if (c == NULL)
    {
        printf("Allocation Failed");
        return NULL;
    }

    return c;
}

double *allocMat(const int N, const int val)
{
    double *mat = (double *)malloc(N * N * sizeof(double));
    if (mat == NULL)
        return NULL;

    if (val == 1)
    {
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                mat[i * N + j] = sin(i) * cos(j) + sqrt(i + j + val);
            }
        }
    }
    else
    {
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                mat[i * N + j] = cos(i) * sin(j) + sqrt(i + j + val);
            }
        }
    }

    return mat;
}

double *square_mat(double *const a, double *const b, const int N)
{
    double *c = allocMatZeros(N);
    if (c == NULL)
    {
        free(a);
        free(b);
        exit(1);
    }

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            double sum = 0.0;
            for (int k = 0; k < N; k++)
            {
                sum += a[i * N + k] * b[k * N + j];
            }
            c[i * N + j] = sum;
        }
    }
    return c;
}

double *square_m1(double *const a, double *const b, const int N)
{
    double *c = allocMatZeros(N);
    if (c == NULL)
    {
        free(a);
        free(b);
        exit(1);
    }

#pragma omp parallel for shared(c, a, b, N) schedule(dynamic)
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            double sum = 0.0;
            for (int k = 0; k < N; k++)
            {
                sum += a[i * N + k] * b[k * N + j];
            }
            c[i * N + j] = sum;
        }
    }

    return c;
}

double *square_m2(double *const a, double *const b, const int N)
{
    double *c = allocMatZeros(N);
    if (c == NULL)
    {
        free(a);
        free(b);
        exit(1);
    }

#pragma omp parallel for collapse(2) shared(a, b, c, N)
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            double sum = 0.0;
            for (int k = 0; k < N; k++)
            {
                sum += a[i * N + k] * b[k * N + j];
            }
            c[i * N + j] = sum;
        }
    }

    return c;
}

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        printf("Error!!\nInsufficient input expected: ./{prog} {N} {mode}\n");
        return 1;
    }

    const int N = atoi(argv[1]);
    const int mode = atoi(argv[2]);

    int threads = (mode == 5) ? 1 : 4;
    omp_set_num_threads(threads);

    printf("\n========================================================\n");
    printf("N: \t %d | Mode: %d | Threads: %d", N, mode, omp_get_max_threads());
    printf("\n========================================================\n");

    double *A = allocMat(N, 1);
    if (!A)
        exit(1);
    double *B = allocMat(N, 2);
    if (!B)
    {
        free(A);
        exit(1);
    }

    double *C = NULL;
    double start = 0, m_time = 0;
    double sum_val, sum_val2, max_val;
    long long check_val;

    if (mode == 0)
    {
        start = omp_get_wtime();
        C = square_mat(A, B, N);
        m_time = omp_get_wtime() - start;
    }
    else if (mode == 1)
    {
        start = omp_get_wtime();
        C = square_m1(A, B, N);
        m_time = omp_get_wtime() - start;
    }

    sum_val = sum_mat1(C, N);
    max_val = max_mat1(C, N);
    check_val = checksum(C, N);

    printf("Analytics Summary:\n");
    printf("Multiplication: %f s\n", m_time);

    printf("--------------------------------------------------------\n");

    free(A);
    free(B);

    if (C != NULL)
    {

        free(C);
    }

    return 0;
}