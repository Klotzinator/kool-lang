#ifndef PARAMS_H
#define PARAMS_H

#define BUF_SIZE 4096
#define MAX_TOKENS 128
#define MAX_VARIABLES 32
#define MAX_FUNCTIONS 32
#define MAX_EXPRESSIONS_PER_FUNC 24

struct variable {
    char* variable_name;
    double variable_value;
};

struct tok_stack {
    int performed[MAX_EXPRESSIONS_PER_FUNC];
    int top;
};

struct function{
    char* function_name;
    struct variable vars_passed[MAX_VARIABLES]; /* These will be pointers to the variable strings*/
    struct tok_stack token_list;
    /* This references the arithmetic operators/statements from the enum perforemd inside of the function. */
    struct function* calls;
};


typedef struct {
    struct variable variables[MAX_VARIABLES];
    struct function functions[MAX_FUNCTIONS];
    int function_index;
    int variable_index;
}global_symbols;



const char* language_constants[] = {"+", "-", "*", "/", "var", "func", "(", ")", "&var", "ret", ";", "=", "jump", "!jump"};



typedef enum
{
    ADD_OPERATOR,
    SUB_OPERATOR,
    MUL_OPERATOR,
    DIV_OPERATOR,
    VAR_DECLARATION,
    FUNC_DECLARATION,
    FUNC_SPAN_START,
    FUNC_SPAN_STOP,
    FUNC_VARIABLE_DECLARATION,
    RETURN_STATEMENT,
    COMMENT,
    COMPARE,
    JUMP,
    JUMP_NOT_EQUAL,
    CONST_DECLARATION,
    VARIABLE,
    FUNC_LABEL,
    UNKNOWN_OPERATOR // the unknown operators will (hopefully) be omitted by the end of the variable detection logic.
}token_type;

#endif
