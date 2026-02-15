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