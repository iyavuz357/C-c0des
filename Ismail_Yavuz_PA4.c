#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_MODULES 100
#define MAX_NAME_LENGTH 31
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int is_calculated;
    int value;
} Module;

Module modules[MAX_MODULES];
int module_count = 0;

// Helper function to remove extra spaces
void remove_extra_spaces(char *str) {
    char *start = str;
    char *end = str + strlen(str) - 1;
    while (isspace(*start)) start++;
    while (end > start && isspace(*end)) end--;
    *(end + 1) = '\0';
    if (start != str) {
        memmove(str, start, end - start + 2);
    }
}

// Check if module name is valid
int is_valid_module_name(const char* name) {
    if (strlen(name) == 0 || strlen(name) > 30) return 0;
    if (isdigit(name[0])) return 0;
    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalnum(name[i]) && name[i] != '_') return 0;
    }
    return 1;
}

// Find the index of a module by its name
int find_module_index_by_name(const char* module_name) {
    for (int i = 0; i < module_count; i++) {
        if (strcmp(modules[i].name, module_name) == 0) {
            return i;
        }
    }
    return -1;
}

// Declare the function to find undefined modules before using it
char* find_undefined_modules_in_description(const char* module_description);

// Function to define a module
void define_module(const char* module_name) {
    if (module_count >= MAX_MODULES) {
        fprintf(stderr, "Error: Module limit exceeded\n");
        exit(1);
    }

    int existing_index = find_module_index_by_name(module_name);
    if (existing_index != -1) {
        printf("Define %s: ", module_name);
        scanf(" %[^\n]", modules[existing_index].description);
        modules[existing_index].is_calculated = 0;
        return;
    }

    strcpy(modules[module_count].name, module_name);
    printf("Define %s: ", module_name);
    scanf(" %[^\n]", modules[module_count].description);
    modules[module_count].is_calculated = 0;
    module_count++;
}

// Function to recursively calculate the value of a module
int calculate_module_value(const char* module_name) {
    int module_index = find_module_index_by_name(module_name);
    if (module_index == -1) {
        fprintf(stderr, "Error: Module not found - %s\n", module_name);
        exit(1);
    }

    if (modules[module_index].is_calculated) {
        return modules[module_index].value;
    }

    char description[MAX_DESCRIPTION_LENGTH];
    strcpy(description, modules[module_index].description);
    int total_value = 0;

    char* operand = strtok(description, "+");
    while (operand != NULL) {
        remove_extra_spaces(operand);
        
        // If operand contains multiplication
        if (strchr(operand, '*') == NULL) {
            // Simple integer addition
            total_value += atoi(operand);
        } else {
            char* scalar_end = strchr(operand, '*');
            int scalar_value = atoi(operand);
            char* module_part = scalar_end + 1;
            remove_extra_spaces(module_part);
            
            // Recursively calculate the module's value
            int sub_module_value = calculate_module_value(module_part);
            total_value += scalar_value * sub_module_value;
        }

        operand = strtok(NULL, "+");
    }

    // Memoize the calculated value
    modules[module_index].value = total_value;
    modules[module_index].is_calculated = 1;

    return total_value;
}

// Function to define and process all modules
void process_all_modules() {
    char initial_module[MAX_NAME_LENGTH];
    printf("Module name?: ");
    scanf("%30s", initial_module);

    if (!is_valid_module_name(initial_module)) {
        fprintf(stderr, "Error: Invalid module name\n");
        return;
    }

    define_module(initial_module);

    // Continuously search for undefined modules
    while (1) {
        int undefined_module_found = 0;

        // Check all modules for undefined sub-modules
        for (int i = 0; i < module_count; i++) {
            char* undefined_module = find_undefined_modules_in_description(modules[i].description);
            if (undefined_module != NULL) {
                define_module(undefined_module);
                free(undefined_module);
                undefined_module_found = 1;
                break; // Start over to ensure all dependencies are resolved
            }
        }

        // If no undefined modules found, break the loop
        if (!undefined_module_found) {
            break;
        }
    }

    // Calculate and print the value of the initial module
    int result = calculate_module_value(initial_module);
    printf("%d\n", result);
}

// Function to find undefined modules in a description
char* find_undefined_modules_in_description(const char* module_description) {
    char temp_description[MAX_DESCRIPTION_LENGTH];
    strcpy(temp_description, module_description);
    char* operand = strtok(temp_description, "+");
    while (operand != NULL) {
        remove_extra_spaces(operand);
        if (strchr(operand, '*') != NULL) {
            char* module_part = strchr(operand, '*') + 1;
            remove_extra_spaces(module_part);
            if (find_module_index_by_name(module_part) == -1) {
                return strdup(module_part);
            }
        }
        operand = strtok(NULL, "+");
    }
    return NULL;
}

int main() {
    process_all_modules();
    return 0;
}