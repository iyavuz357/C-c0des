#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_VALUES 200

// Skip whitespace and return new index
int skipWhitespace(const char *line, int index) {
    while (isspace(line[index])) {
        index++;
    }
    return index;
}

// Function to parse a single monomial term and return the updated index in the string
int parseTerm(const char *line, int *index, double *coefficient, int *x_exp, int *y_exp) {
    *coefficient = 1.0;  // Default coefficient
    *x_exp = 0;
    *y_exp = 0;
    int sign = 1;

    // Skip initial whitespace
    *index = skipWhitespace(line, *index);

    // Handle sign
    if (line[*index] == '-') {
        sign = -1;
        (*index)++;
        *index = skipWhitespace(line, *index);
    } else if (line[*index] == '+') {
        (*index)++;
        *index = skipWhitespace(line, *index);
    }

    // Parse coefficient if specified
    char *endptr;
    double parsed_coef = strtod(&line[*index], &endptr);
    if (endptr != &line[*index]) {
        *coefficient = parsed_coef * sign;
        *index += (endptr - &line[*index]);
        *index = skipWhitespace(line, *index);
    } else {
        *coefficient = 1.0 * sign;
    }

    // Parse variables and their powers
    while (line[*index] == 'x' || line[*index] == 'y') {
        if (line[*index] == 'x') {
            *x_exp = 1;
            (*index)++;
            if (line[*index] == '^') {
                (*index)++;
                char *power_end;
                int power = strtol(&line[*index], &power_end, 10);
                if (power > 0) {  // Validate power is positive
                    *x_exp = power;
                    *index += (power_end - &line[*index]);
                }
            }
        } else if (line[*index] == 'y') {
            *y_exp = 1;
            (*index)++;
            if (line[*index] == '^') {
                (*index)++;
                char *power_end;
                int power = strtol(&line[*index], &power_end, 10);
                if (power > 0) {  // Validate power is positive
                    *y_exp = power;
                    *index += (power_end - &line[*index]);
                }
            }
        }
        *index = skipWhitespace(line, *index);
    }

    return *index;
}

// Function to evaluate a polynomial for given x, y values
double evaluatePolynomial(const char *polynomial, double x, double y) {
    int index = 0;
    double result = 0.0;

    // Skip initial whitespace
    index = skipWhitespace(polynomial, index);

    while (polynomial[index] != '\0') {
        double coefficient = 0.0;
        int x_exp = 0, y_exp = 0;

        // Parse and evaluate each term
        index = parseTerm(polynomial, &index, &coefficient, &x_exp, &y_exp);
        
        // Calculate term value using pre-calculated powers for efficiency
        double x_power = (x_exp > 0) ? pow(x, x_exp) : 1.0;
        double y_power = (y_exp > 0) ? pow(y, y_exp) : 1.0;
        result += coefficient * x_power * y_power;

        // Skip whitespace between terms
        index = skipWhitespace(polynomial, index);
    }

    return result;
}

int main() {
    FILE *valuesFile = fopen("values.txt", "r");
    FILE *polynomialsFile = fopen("polynomials.txt", "r");
    FILE *outputFile = fopen("evaluations.txt", "w");

    if (!valuesFile || !polynomialsFile || !outputFile) {
        if (valuesFile) fclose(valuesFile);
        if (polynomialsFile) fclose(polynomialsFile);
        if (outputFile) fclose(outputFile);
        perror("Error opening files");
        return 1;
    }

    // Read all (x, y) pairs from values.txt
    double x_values[MAX_VALUES], y_values[MAX_VALUES];
    int value_count = 0;
    while (value_count < MAX_VALUES && 
           fscanf(valuesFile, "%lf %lf", &x_values[value_count], &y_values[value_count]) == 2) {
        value_count++;
    }

    if (value_count == 0) {
        fprintf(stderr, "No valid value pairs found in values.txt\n");
        fclose(valuesFile);
        fclose(polynomialsFile);
        fclose(outputFile);
        return 1;
    }

    // Read and evaluate each polynomial line-by-line
    char polynomial[MAX_LINE_LENGTH + 1];  // +1 for null terminator
    while (fgets(polynomial, sizeof(polynomial), polynomialsFile)) {
        // Remove trailing whitespace and newline
        int len = strlen(polynomial);
        while (len > 0 && isspace(polynomial[len - 1])) {
            polynomial[--len] = '\0';
        }

        if (len == 0) continue;  // Skip empty lines

        // Evaluate polynomial for each value pair
        for (int i = 0; i < value_count; i++) {
            double result = evaluatePolynomial(polynomial, x_values[i], y_values[i]);
            fprintf(outputFile, "%.2f%s", result, (i < value_count - 1) ? " " : "");
        }
        fprintf(outputFile, "\n");
    }

    // Clean up
    fclose(valuesFile);
    fclose(polynomialsFile);
    fclose(outputFile);
    return 0;
}