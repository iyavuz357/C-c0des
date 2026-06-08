#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* We define gate types as an enum */
typedef enum {
    G_INPUT = 0,
    G_OUTPUT,
    G_AND,
    G_OR,
    G_NOT,
    G_FLIPFLOP
} GateType;
/* Forward declarations of our logic/characteristic functions */
int and_function(int *inputs, int n);
int or_function(int *inputs, int n);
int not_function(int *inputs, int n);
int flipflop_function(int *inputs, int n);

typedef struct gate {
    GateType type;
    char name[20];
    struct gate *input_gates[10];
    int number_of_inputs;
    int output;         /* This gate's output for the current simulation */
    int former_out;     /* for FLIPFLOP gates */
    int evaluated;      /* Flag: 1 if evaluated in current simulation, else 0 */
    int (*characteristic_function)(int*, int);
} Gate;

static Gate **input_gates = NULL;
static Gate **output_gates = NULL;
static Gate **other_gates = NULL;


static Gate **all_gates = NULL;

static int input_count = 0, input_capacity = 0;
static int output_count = 0, output_capacity = 0;
static int other_count = 0, other_capacity = 0;
static int all_count = 0, all_capacity = 0;

/* Function prototypes */
void init_arrays();
void cleanup_arrays();
Gate *create_gate(const char *type_str, const char *name_str);
void create_connection(const char *from_name, const char *to_name);
Gate *find_gate_by_name(const char *name);
int evaluate(Gate *g);
void reset_gates();  

/* Helper function to add a gate pointer to all_gates array */
void add_to_all_gates(Gate *g);
/* Helper function to add a gate pointer to input_gates, output_gates, or other_gates arrays */
void add_to_input_gates(Gate *g);
void add_to_output_gates(Gate *g);
void add_to_other_gates(Gate *g);

/* Characteristic (logic) functions */
int and_function(int *inputs, int n) {
    for(int i = 0; i < n; i++) {
        if(inputs[i] == 0)
            return 0;
    }
    return 1;
}
int or_function(int *inputs, int n) {
    for(int i = 0; i < n; i++) {
        if(inputs[i] == 1)
            return 1;
    }
    return 0;
}
int not_function(int *inputs, int n) {
    if(n > 0) {
        return inputs[0] ? 0 : 1;
    }
    return 0; 
}
int flipflop_function(int *inputs, int n) {
    return (n > 0) ? inputs[0] : 0;
}
int main() {
    init_arrays();

    FILE *fcirc = fopen("circuit.txt", "r");
    if(!fcirc) {
        fprintf(stderr, "Error: cannot open circuit.txt\n");
        cleanup_arrays();
        return 1;
    }
    char line[128];
    while(fgets(line, sizeof(line), fcirc)) {
        /* Trim newline if exists */
        char *newline = strchr(line, '\n');
        if(newline) *newline = '\0';
        char keyword[32], word2[32], word3[32];
        keyword[0] = '\0';
        word2[0]   = '\0';
        word3[0]   = '\0';

        int num_tokens = sscanf(line, "%31s %31s %31s", keyword, word2, word3);

        if(num_tokens < 1) {
            continue;
        }
        if(strcmp(keyword, "GATE") == 0 && num_tokens == 3) {
            /* e.g. GATE AND and1 */
            create_gate(word2, word3);
        }
        else if(strcmp(keyword, "CONNECTION") == 0 && num_tokens == 3) {
            /* e.g. CONNECTION and1 or1 */
            create_connection(word2, word3);
        }
        else { 
        }
    }
    fclose(fcirc);
    FILE *fin = fopen("input.txt", "r");
    if(!fin) {
        fprintf(stderr, "Error: cannot open input.txt\n");
        cleanup_arrays();
        return 1;
    }
    while(fgets(line, sizeof(line), fin)) {
        /* Trim newline */
        char *newline2 = strchr(line, '\n');
        if(newline2) *newline2 = '\0';
        /* If line is empty, skip */
        if(strlen(line) == 0) {
            continue;
        }
        /* Reset gate evaluations for the new simulation line */
        reset_gates();
        if((int)strlen(line) != input_count) {
        }
        /* Assign these bits to the input gates in order */
        for(int i = 0; i < input_count; i++) {
            if(line[i] == '0') {
                input_gates[i]->output = 0;  /* directly store the input gate's output as 0 */
            } else {
                input_gates[i]->output = 1;  /* store as 1 */
            }
        }
        char result_str[256];
        int pos = 0;
        for(int i = 0; i < output_count; i++) {
            int val = evaluate(output_gates[i]);
            result_str[pos++] = (val == 0) ? '0' : '1';
        }
        result_str[pos] = '\0';
        printf("%s\n", result_str);
    }
    fclose(fin);
    cleanup_arrays();
    return 0;
}
/* Initialize the pointer arrays. We start with a capacity of e.g. 10 each. */
void init_arrays() {
    input_capacity = 10;
    output_capacity = 10;
    other_capacity = 10;
    all_capacity = 10;

    input_gates = (Gate **)malloc(input_capacity * sizeof(Gate *));
    output_gates = (Gate **)malloc(output_capacity * sizeof(Gate *));
    other_gates = (Gate **)malloc(other_capacity * sizeof(Gate *));
    all_gates = (Gate **)malloc(all_capacity * sizeof(Gate *));

    input_count = output_count = other_count = all_count = 0;
}

/* Cleanup all allocated gates and the arrays themselves */
void cleanup_arrays() {
    /* First free all Gate structs in all_gates */
    for(int i = 0; i < all_count; i++) {
        free(all_gates[i]);
    }
    /* Then free the arrays themselves */
    free(input_gates);
    free(output_gates);
    free(other_gates);
    free(all_gates);
}

void reallocate_array(char which) {
    if(which == 'I') {
        input_capacity *= 2;
        Gate **new_arr = (Gate **)malloc(input_capacity * sizeof(Gate *));
        for(int i = 0; i < input_count; i++) {
            new_arr[i] = input_gates[i];
        }
        free(input_gates);
        input_gates = new_arr;
    } else if(which == 'O') {
        output_capacity *= 2;
        Gate **new_arr = (Gate **)malloc(output_capacity * sizeof(Gate *));
        for(int i = 0; i < output_count; i++) {
            new_arr[i] = output_gates[i];
        }
        free(output_gates);
        output_gates = new_arr;
    } else if(which == 'R') {
        other_capacity *= 2;
        Gate **new_arr = (Gate **)malloc(other_capacity * sizeof(Gate *));
        for(int i = 0; i < other_count; i++) {
            new_arr[i] = other_gates[i];
        }
        free(other_gates);
        other_gates = new_arr;
    } else if(which == 'A') {
        all_capacity *= 2;
        Gate **new_arr = (Gate **)malloc(all_capacity * sizeof(Gate *));
        for(int i = 0; i < all_count; i++) {
            new_arr[i] = all_gates[i];
        }
        free(all_gates);
        all_gates = new_arr;
    }
}

/* Add a gate pointer to the global all_gates pointer array for searching by name. */
void add_to_all_gates(Gate *g) {
    if(all_count >= all_capacity) {
        reallocate_array('A');
    }
    all_gates[all_count++] = g;
}

/* Add a gate pointer to input_gates array */
void add_to_input_gates(Gate *g) {
    if(input_count >= input_capacity) {
        reallocate_array('I');
    }
    input_gates[input_count++] = g;
}
/* Add a gate pointer to output_gates array */
void add_to_output_gates(Gate *g) {
    if(output_count >= output_capacity) {
        reallocate_array('O');
    }
    output_gates[output_count++] = g;
}
/* Add a gate pointer to other_gates array */
void add_to_other_gates(Gate *g) {
    if(other_count >= other_capacity) {
        reallocate_array('R');
    }
    other_gates[other_count++] = g;
}

Gate *create_gate(const char *type_str, const char *name_str) {
    Gate *g = (Gate *)malloc(sizeof(Gate));
    memset(g, 0, sizeof(Gate));  /* zero out Copy the name */
    strncpy(g->name, name_str, 19);
    g->name[19] = '\0'; /* ensure null-terminated */

    g->number_of_inputs = 0;
    g->output = 0;
    g->former_out = 0;
    g->evaluated = 0;
    g->characteristic_function = NULL;

    /* Figure out gate type */
    if(strcmp(type_str, "INPUT") == 0) {
        g->type = G_INPUT;
        g->characteristic_function = NULL; 
        add_to_input_gates(g);
    }
    else if(strcmp(type_str, "OUTPUT") == 0) {
        g->type = G_OUTPUT;
        g->characteristic_function = NULL;
        add_to_output_gates(g);
    }
    else if(strcmp(type_str, "AND") == 0) {
        g->type = G_AND;
        g->characteristic_function = and_function;
        add_to_other_gates(g);
    }
    else if(strcmp(type_str, "OR") == 0) {
        g->type = G_OR;
        g->characteristic_function = or_function;
        add_to_other_gates(g);
    }
    else if(strcmp(type_str, "NOT") == 0) {
        g->type = G_NOT;
        g->characteristic_function = not_function;
        add_to_other_gates(g);
    }
    else if(strcmp(type_str, "FLIPFLOP") == 0) {
        g->type = G_FLIPFLOP;
        g->characteristic_function = flipflop_function;
        add_to_other_gates(g);
    }
    else {
        /* Not expected by the problem statement, ignore or handle error */
        free(g);
        return NULL;
    }
    add_to_all_gates(g);

    return g;
}

void create_connection(const char *from_name, const char *to_name) {
    Gate *from_gate = find_gate_by_name(from_name);
    Gate *to_gate   = find_gate_by_name(to_name);

    if(!from_gate || !to_gate) {
        return;
    }
    /* attach from_gate as an input to to_gate */
    if(to_gate->number_of_inputs < 10) {
        to_gate->input_gates[to_gate->number_of_inputs] = from_gate;
        to_gate->number_of_inputs++;
    } else {
    }
}
/* Find a gate by name  */
Gate *find_gate_by_name(const char *name) {
    for(int i = 0; i < all_count; i++) {
        if(strcmp(all_gates[i]->name, name) == 0) {
            return all_gates[i];
        }
    }
    return NULL;
}
/* Evaluate the gate's output recursively, if not already evaluated */
int evaluate(Gate *g) {
    if(g->evaluated) {
        return g->output;
    }

    if(g->type == G_INPUT) {
        g->evaluated = 1;
        return g->output;
    }
    int input_values[10];
    for(int i = 0; i < g->number_of_inputs; i++) {
        input_values[i] = evaluate(g->input_gates[i]);
    }

    if(g->type == G_OUTPUT) {
        if(g->number_of_inputs == 1) {
            g->output = input_values[0];
        } else {
            g->output = input_values[0];
        }
        g->evaluated = 1;
        return g->output;
    }

    /* For AND, OR, NOT, FLIPFLOP gates, call the characteristic function. */
    if(g->type == G_AND || g->type == G_OR || g->type == G_NOT || g->type == G_FLIPFLOP) {
        int out_val = g->characteristic_function(input_values, g->number_of_inputs);

        /* For flipflop, store out_val in g->former_out for the next iteration. */
        if(g->type == G_FLIPFLOP) {
            g->output = out_val;
            g->evaluated = 1;
            g->former_out = g->output; 
            return g->output;
        } else {
            /* Normal gate */
            g->output = out_val;
            g->evaluated = 1;
            return g->output;
        }
    }
    /* Should never reach here  */
    g->evaluated = 1;
    return g->output;
}
void reset_gates() {
    int i;
    for(i = 0; i < input_count; i++) {
        input_gates[i]->evaluated = 0;
    }
    for(i = 0; i < other_count; i++) {
        other_gates[i]->evaluated = 0;
    }
    for(i = 0; i < output_count; i++) {
        output_gates[i]->evaluated = 0;
    }
}