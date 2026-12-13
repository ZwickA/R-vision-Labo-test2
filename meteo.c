/*
 * Training Lab - Meteo module implementation
 * Constraint: NO printf, NO <stdio.h> in this file.
 */

#include "meteo.h"
#include <stddef.h>
#include <stdlib.h>
#include <math.h>

#define DEMO_GRID { \
    { 12, -5, 28, 15 }, \
    { -2, 34, 10, -8 }, \
    { 20, 15, -5, 22 }  \
}

void meteo_fill_random(int m[][NB_COLS], int rows, int min, int max)
{
    /* TODO */
    (void)m; (void)rows; (void)min; (void)max;
}

void meteo_fill_demo(int m[][NB_COLS], int rows)
{
    /* TODO */
    (void)m; (void)rows;
}

int meteo_row_sum(const int m[][NB_COLS], int row)
{
    /* TODO */
    (void)m; (void)row;
    return 0;
}

int meteo_col_sum(const int m[][NB_COLS], int rows, int col)
{
    /* TODO */
    (void)m; (void)rows; (void)col;
    return 0;
}

int meteo_total_sum(const int m[][NB_COLS], int rows)
{
    /* TODO: reuse meteo_row_sum (DRY) */
    (void)m; (void)rows;
    return 0;
}

void meteo_transpose(const int src[][NB_COLS], int rows, int dst[][NB_ROWS])
{
    /* TODO */
    (void)src; (void)rows; (void)dst;
}

void meteo_min_max(const int m[][NB_COLS], int rows,
                   int *min_val, int *min_row, int *min_col,
                   int *max_val, int *max_row, int *max_col)
{
    /* TODO: check NULL pointers, initialize from m[0][0] BEFORE loops */
    (void)m; (void)rows;
    (void)min_val; (void)min_row; (void)min_col;
    (void)max_val; (void)max_row; (void)max_col;
}

int meteo_safe_divide(double num, double den, double *result)
{
    /* TODO: check NULL and fabs(den) < METEO_EPSILON */
    (void)num; (void)den; (void)result;
    return 0;
}

void meteo_extract_row(const int m[][NB_COLS], int row, double out[])
{
    /* TODO */
    (void)m; (void)row; (void)out;
}

double meteo_array_mean(const double a[], int n)
{
    /* TODO: return 0.0 if n <= 0 */
    (void)a; (void)n;
    return 0.0;
}

double meteo_array_std_dev(const double a[], int n)
{
    /* TODO: compute mean ONCE before loop, divide by n (population) */
    (void)a; (void)n;
    return 0.0;
}

void meteo_sort_ascending(double a[], int n)
{
    /* TODO: in-place sort */
    (void)a; (void)n;
}