#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_BIGRAMS 841  // 27 * 27 possible bigrams
#define BUFFER_SIZE 1024 // Buffer size for file names
#define CHAR_COUNT 27    // 26 letters + 1 space

const char characters[] = "abcdefghijklmnopqrstuvwxyz ";

// Function to calculate the index of a bigram
int getBigramIndex(char first, char second) {
    // Validate characters to ensure they are within the allowed range
    if (((first >= 'a' && first <= 'z') || first == ' ') &&
        ((second >= 'a' && second <= 'z') || second == ' ')) {
        int idx1 = (first == ' ') ? 26 : first - 'a'; // Index for the first character
        int idx2 = (second == ' ') ? 26 : second - 'a'; // Index for the second character
        return idx1 * CHAR_COUNT + idx2; // Calculate unique index for the bigram
    } else {
        return -1; // Return -1 for invalid characters
    }
}

// Function to calculate bigram frequencies for a given file
void calculateBigramFrequencies(const char *filename, double *frequencies) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char prev = '\0', current;
    int totalBigrams = 0; // Total number of valid bigrams
    int counts[MAX_BIGRAMS] = {0}; // Array to store counts of each bigram

    // Read the file character by character
    while ((current = fgetc(file)) != EOF) {
        // Check if the current character is valid (a-z or space)
        if ((current >= 'a' && current <= 'z') || current == ' ') {
            if (prev != '\0') { // If there is a previous character, form a bigram
                int index = getBigramIndex(prev, current);
                if (index != -1) { // Check if the bigram index is valid
                    counts[index]++;
                    totalBigrams++;
                }
            }
            prev = current; // Update the previous character
        } else {
            continue; // Skip invalid characters without resetting 'prev'
        }
    }

    fclose(file);

    if (totalBigrams == 0) {
        fprintf(stderr, "Warning: No bigrams found in file %s\n", filename);
    }

    // Calculate frequencies of each bigram
    for (int i = 0; i < MAX_BIGRAMS; i++) {
        frequencies[i] = (double)counts[i] / totalBigrams;
    }
}

// Function to calculate dissimilarity between two frequency distributions
double calculateDissimilarity(const double *freq1, const double *freq2) {
    double dissimilarity = 0.0;
    for (int i = 0; i < MAX_BIGRAMS; i++) {
        dissimilarity += fabs(freq1[i] - freq2[i]); // Sum the absolute differences
    }
    return dissimilarity;
}


int main() {
    int n; // Number of language files
    char languageX[BUFFER_SIZE]; // Name of the reference file 
    char languageFiles[100][BUFFER_SIZE]; // Array to store file names of language files

    // Get user input for the number of files and their names
    printf("Enter the number of language files (n): ");
    scanf("%d", &n);

    printf("Enter the name of language_x file: ");
    scanf("%s", languageX);

    for (int i = 0; i < n; i++) {
        printf("Enter the name of language_%d file: ", i + 1);
        scanf("%s", languageFiles[i]);
    }

    // Calculate bigram frequencies for language_x
    double freqX[MAX_BIGRAMS] = {0};
    calculateBigramFrequencies(languageX, freqX);

    // Calculate dissimilarity scores for each language file
    for (int i = 0; i < n; i++) {
        double freqCurrent[MAX_BIGRAMS] = {0};
        calculateBigramFrequencies(languageFiles[i], freqCurrent);
        double dissimilarity = calculateDissimilarity(freqX, freqCurrent);
        printf("%.6f\n", dissimilarity); // Print dissimilarity score
    }

    return 0;
}