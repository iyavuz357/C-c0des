#include <stdio.h>
#include <stdlib.h>

#define X 2
#define Y 3

int main() {
    FILE *file;
    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("file cannot open.\n");
        return 1; 
    }
    fclose(file);
    printf("closed the file.\n");

    return 0;
}