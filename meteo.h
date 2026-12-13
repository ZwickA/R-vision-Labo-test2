#pragma once

#define NB_ROWS 3
#define NB_COLS 4
#define METEO_EPSILON 1e-9

/* 2D grid operations */
void meteo_fill_random(int m[][NB_COLS], int rows, int min, int max);
void meteo_fill_demo(int m[][NB_COLS], int rows);
int meteo_row_sum(const int m[][NB_COLS], int row);
int meteo_col_sum(const int m[][NB_COLS], int rows, int col);
int meteo_total_sum(const int m[][NB_COLS], int rows);
void meteo_transpose(const int src[][NB_COLS], int rows, int dst[][NB_ROWS]);

/* Pass-by-address operations (must check NULL pointers) */
void meteo_min_max(const int m[][NB_COLS], int rows,
                   int *min_val, int *min_row, int *min_col,
                   int *max_val, int *max_row, int *max_col);
int meteo_safe_divide(double num, double den, double *result);

/* 1D array operations */
void meteo_extract_row(const int m[][NB_COLS], int row, double out[]);
double meteo_array_mean(const double a[], int n);
double meteo_array_std_dev(const double a[], int n);
void meteo_sort_ascending(double a[], int n);