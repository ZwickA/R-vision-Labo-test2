/*
 * Training Lab - Thermal Lab main program
 */

#include <stdio.h>
#include <stdlib.h>
#include "meteo.h"

/* Menu choices */
#define CHOICE_QUIT 0
#define CHOICE_RANDOM 1
#define CHOICE_DEMO 2
#define CHOICE_SHOW 3
#define CHOICE_TRANSPOSE 4
#define CHOICE_EXTREMES 5
#define CHOICE_ROW_ANALYSIS 6

/* Random & status constants */
#define DEFAULT_SEED 42
#define TEMP_MIN -10
#define TEMP_MAX 40
#define READ_EOF 0
#define READ_OK 1
#define EXIT_OK 0
#define EXIT_EOF 1
#define RATIO_UNTOUCHED -1.0

/* Formatting widths */
#define ROW_LABEL_WIDTH 5
#define CELL_WIDTH 5
#define TOTAL_WIDTH 6

/* Prototypes */
void print_menu(void);
int read_int(const char *prompt, int min, int max, int *value);
void print_grid(const int m[][NB_COLS], int rows);
void print_transposed(const int m[][NB_ROWS], int rows);

void print_menu(void)
{
    printf("=========== THERMAL LAB ===========\n");
    printf("  %d - Fill grid with random values\n", CHOICE_RANDOM);
    printf("  %d - Load demonstration grid\n", CHOICE_DEMO);
    printf("  %d - Show grid with totals\n", CHOICE_SHOW);
    printf("  %d - Transpose grid\n", CHOICE_TRANSPOSE);
    printf("  %d - Grid extremes and safe ratio\n", CHOICE_EXTREMES);
    printf("  %d - Analyse a row (1D stats & sort)\n", CHOICE_ROW_ANALYSIS);
    printf("  %d - Quit\n", CHOICE_QUIT);
    printf("===================================\n");
}

int main(int argc, char *argv[])
{
    /* TODO: declare grid, transposed, loaded, running BEFORE the loop */
    /* TODO: seed srand ONCE using argc/argv or DEFAULT_SEED */
    (void)argc; (void)argv;

    return EXIT_OK;
}

int read_int(const char *prompt, int min, int max, int *value)
{
    /* TODO: return READ_OK (1) on success, READ_EOF (0) on EOF */
    (void)prompt; (void)min; (void)max; (void)value;
    return READ_EOF;
}

void print_grid(const int m[][NB_COLS], int rows)
{
    /* TODO */
    (void)m; (void)rows;
}

void print_transposed(const int m[][NB_ROWS], int rows)
{
    /* TODO */
    (void)m; (void)rows;
}