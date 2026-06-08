#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 1024  // Maximum grid dimensions

/*
  Function Prototypes
*/
int readTextGrid(const char *filename, int ***grid, int *rows, int *cols);
void writeTextGrid(const char *filename, int **grid, int rows, int cols);
void findConnectedComponents(int **grid, int rows, int cols);
void labelRegion(int **grid, int rows, int cols, int startRow, int startCol, int label);
int readPPM(const char *filename, int ***grid, int *rows, int *cols);
void writePPM(const char *filename, int **grid, int rows, int cols);
static void colorMap(int label, int *R, int *G, int *B);

int main(void) {
    int **grid = NULL;   // Grid for text file
    int **ppmGrid = NULL; // Grid for PPM file
    int n = 0, m = 0;    // Dimensions of the text grid
    int pn = 0, pm = 0;  // Dimensions of the PPM grid

    // Read and process text grid
    if (readTextGrid("input.txt", &grid, &n, &m) == 0) {
        findConnectedComponents(grid, n, m);  // Label components
        writeTextGrid("output.txt", grid, n, m);  // Write output
    }

    // Cleanup text grid memory
    for (int i = 0; i < n; i++) free(grid[i]);
    free(grid);

    // Handle PPM file if available
    if (readPPM("input.ppm", &ppmGrid, &pn, &pm) == 0) {
        findConnectedComponents(ppmGrid, pn, pm);
        writePPM("output.ppm", ppmGrid, pn, pm);
    }

    // Cleanup PPM grid memory
    for (int i = 0; i < pn; i++) free(ppmGrid[i]);
    free(ppmGrid);

    return 0;
}

// Reads grid from a text file
int readTextGrid(const char *filename, int ***grid, int *rows, int *cols) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return -1;

    if (fscanf(fp, "%d %d", rows, cols) != 2 || *rows <= 0 || *cols <= 0 || *rows > MAX_DIM || *cols > MAX_DIM) {
        fclose(fp);
        return -2;
    }

    *grid = malloc((*rows) * sizeof(int *));
    for (int i = 0; i < *rows; i++) {
        (*grid)[i] = malloc((*cols) * sizeof(int));
        for (int j = 0; j < *cols; j++) {
            if (fscanf(fp, "%d", &(*grid)[i][j]) != 1) {
                fclose(fp);
                return -3;
            }
        }
    }

    fclose(fp);
    return 0;
}

// Writes the grid to a text file
void writeTextGrid(const char *filename, int **grid, int rows, int cols) {
    FILE *fp = fopen(filename, "w");
    if (!fp) return;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            fprintf(fp, "%d ", grid[i][j]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

// Labels connected components in the grid
void findConnectedComponents(int **grid, int rows, int cols) {
    int currentLabel = 2;  // Start labeling from 2
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 1) {  // Unlabeled cell
                labelRegion(grid, rows, cols, i, j, currentLabel++);
            }
        }
    }
}
// Labels a connected region using a stack-based DFS
void labelRegion(int **grid, int rows, int cols, int startRow, int startCol, int label) {
    const int dir[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int stackSize = rows * cols;
    int (*stack)[2] = malloc(stackSize * sizeof(int[2]));
    int top = 0;

    stack[top][0] = startRow;
    stack[top++][1] = startCol;
    grid[startRow][startCol] = label;

    while (top > 0) {
        int r = stack[--top][0], c = stack[top][1];
        for (int i = 0; i < 4; i++) {
            int nr = r + dir[i][0], nc = c + dir[i][1];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                grid[nr][nc] = label;
                stack[top][0] = nr;
                stack[top++][1] = nc;
            }
        }
    }

    free(stack);
}
// Reads a PPM file and converts it to a binary grid
int readPPM(const char *filename, int ***grid, int *rows, int *cols) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return -1;

    char format[3];
    if (fscanf(fp, "%2s", format) != 1 || strcmp(format, "P3") != 0) {
        fclose(fp);
        return -2;
    }

    int maxVal;
    if (fscanf(fp, "%d %d %d", cols, rows, &maxVal) != 3 || *rows <= 0 || *cols <= 0 || *rows > MAX_DIM || *cols > MAX_DIM) {
        fclose(fp);
        return -3;
    }
    *grid = malloc((*rows) * sizeof(int *));
    for (int i = 0; i < *rows; i++) {
        (*grid)[i] = malloc((*cols) * sizeof(int));
        for (int j = 0; j < *cols; j++) {
            int R, G, B;
            if (fscanf(fp, "%d %d %d", &R, &G, &B) != 3) {
                fclose(fp);
                return -4;
            }
            (*grid)[i][j] = (R == 255 && G == 255 && B == 255) ? 1 : 0;
        }
    }

    fclose(fp);
    return 0;
}
// Writes a labeled grid to a PPM file
void writePPM(const char *filename, int **grid, int rows, int cols) {
    FILE *fp = fopen(filename, "w");
    if (!fp) return;

    fprintf(fp, "P3\n%d %d\n255\n", cols, rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int R, G, B;
            colorMap(grid[i][j], &R, &G, &B);
            fprintf(fp, "%d %d %d ", R, G, B);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}
// Maps a label to an RGB color
static void colorMap(int label, int *R, int *G, int *B) {
    if (label == 0) {
        *R = 0; *G = 0; *B = 0; // Black
    } else if (label == 1) {
        *R = 255; *G = 255; *B = 255; // White
    } else {
        int idx = (label - 2) % 6;
        switch (idx) {
            case 0: *R = 255; *G = 0; *B = 0; break; // Red
            case 1: *R = 0; *G = 255; *B = 0; break; // Green
            case 2: *R = 0; *G = 0; *B = 255; break; // Blue
            case 3: *R = 255; *G = 255; *B = 0; break; // Yellow
            case 4: *R = 255; *G = 0; *B = 255; break; // Magenta
            case 5: *R = 0; *G = 255; *B = 255; break; // Cyan
        }
    }
}