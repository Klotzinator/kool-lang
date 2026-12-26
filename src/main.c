/*
 *   K(ool)LANG COMPILER
 *   Lisp-esque language by Avery J Klotz
 */

/*
 *   NOTE: this still heavily in development, I don't even have a working evaluator yet lol
 */

/*
 *   NOTE: I used man pages and craftinginterpereters.com as a reference throughout this project.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "params.h"

token_type tokenize(char* buf)
{
    for(int i = 0; i<14; i++) /* Loop through the char constants in params.h return the corresponding enum*/
    {
        if(strcmp(buf, language_constants[i]) == 0) {
            return i;
        }
    }
    if (strcmp(buf, "0") >= 0 && strcmp(buf, "9") <= 0) {
        return CONST_DECLARATION; /* Yes, this is flawed for certain integers, but you'll never need 99 on the dot, don't act like you will. */
    }
    /* I made this as simple as I could, at the expense of the variable consolidator, holy guac that is MESSY*/
    return UNKNOWN_OPERATOR;
}

token_type variable_consolidator(int* token, int token_index, char** token_list, global_symbols *symbol)
{
    switch(token[token_index-1]) {
        case VAR_DECLARATION:
            if(symbol->variable_index != MAX_VARIABLES) {
                symbol->variables[symbol->variable_index].variable_name = strdup(token_list[token_index]);
                printf("variable found! [%s]\n", symbol->variables[symbol->variable_index].variable_name);
                symbol->variable_index++;
            }
            else {
                printf("too many variables, edit header to pass through more variables.");
                return UNKNOWN_OPERATOR;
            }
        case FUNC_VARIABLE_DECLARATION:
            if(symbol->variable_index != MAX_VARIABLES) {
                symbol->variables[symbol->variable_index].variable_name = strdup(token_list[token_index]);
                symbol->functions[symbol->variable_index].vars_passed[symbol->variable_index] = symbol->variables[symbol->variable_index];
                printf("function variable found! [%s]\n", symbol->variables[symbol->variable_index].variable_name);
                printf("it belongs to function [%s]\n",  symbol->functions[symbol->function_index - 1].function_name);
                symbol->variable_index++;
            }
            else {
                printf("too many variables, edit header to pass through more variables.");
                return UNKNOWN_OPERATOR;
            }
            return VARIABLE;
        case FUNC_DECLARATION:
            if(symbol->function_index != MAX_FUNCTIONS) {
                symbol->functions[symbol->function_index].function_name = strdup(token_list[token_index]);
                printf("function found! [%s]\n", symbol->functions[symbol->function_index].function_name);
                symbol->function_index++;
            }
            else {
                printf("too many functions, edit header to pass through more functions.");
                return UNKNOWN_OPERATOR;
            }
            return FUNC_LABEL;
        default:
            break;
    }
    if (token_index == 0) {
        printf("Unknown token found at token: %d, token verbose: [%s]\n", token_index, token_list[token_index]);
        return UNKNOWN_OPERATOR;
    }
    for(int i = 0; i < symbol->variable_index; i++) {
        if (strcmp(token_list[token_index], symbol->variables[i].variable_name) == 0) {
            printf("variable found! [%s]\n", symbol->variables[i].variable_name);
            return VARIABLE;
        }
    }
    for(int i = 0; i < symbol->function_index; i++) {
        if (strcmp(token_list[token_index], symbol->functions[i].function_name) == 0) {
            printf("function found! [%s]\n", symbol->functions[i].function_name);
            return FUNC_LABEL;
        }
    }
    printf("Unknown token found at token: %d, token verbose: [%s]\n", token_index, token_list[token_index]);
    return UNKNOWN_OPERATOR;
}

void cleanse(FILE* fptr, char** token, char* buf, global_symbols *symbol)
{
    for(int i = 0; i<symbol->variable_index;i++) {
        free(symbol->variables[i].variable_name); /* strdup does malloc or something so this is necessary */
    }
    for(int i = 0; i<symbol->function_index;i++) {
        free(symbol->functions[i].function_name); /* BREAKING NEWS: we still need to free memory from the strdup tomfoolery */
    }
    free(buf);
    free(token);
    fclose(fptr);
    return;
    /* This function could be entirely within main, but I want the code to look cleaner and easier to modify. */
}

double evaluate(struct function* func)
{
    for(int i = 0; i<MAX_EXPRESSIONS_PER_FUNC; i++) {
        switch(func->token_list.performed[i]) {
            case ADD_OPERATOR:

        }
    }
    return 0;
}

int main(int argc, char* argv[])
{
    if(argc < 2) {
        perror("not enough arguments provided!");
        return -1;
    }
    global_symbols symbols;
    symbols.function_index = 0;
    symbols.variable_index = 0;
    FILE *fptr = fopen(argv[2], "r");
    if(fptr == NULL) {
        perror("file not found!"); /* Simple error checking to make sure the file is actually there. if it isn't we return an error*/
        return -1;
    }
    char* buf = malloc(BUF_SIZE);
    char** token = malloc(MAX_TOKENS * sizeof(char*));
    if (token == NULL) {
        perror("out of memory!");
    }
    int i = 0;
    int func_declared_flag = 0;
    /* This'll allow me to keep track of if we are in a function easily */
    int toks[MAX_TOKENS];
    grab_new_line: /* Yes, I'm well aware goto statements are ugly but it's necesssary to avoid unnecessary tokens being parsed */
    while(fgets(buf, BUF_SIZE, fptr) != NULL) {
        int func_index = 0;
        char* token1 = strtok(buf, " \t\r\n");
        while(token1 != NULL && i < MAX_TOKENS) {
            token[i] = token1;
            toks[i] = tokenize(token[i]);
            if (func_declared_flag == 1 && func_index != MAX_EXPRESSIONS_PER_FUNC) {
                switch(toks[i]) {
                    case CONST_DECLARATION:
                        symbols.functions[symbols.function_index].vars_passed[func_index++].variable_value = strtod(token[i], &res_tok); /* God I sure hope this works */
                        break;
                    default:
                        break;
                }
                symbols.functions->token_list.performed[func_index] = toks[i];
                /* printf("token identified within the bounds of a function\n"); */
                /* This is commentd line above is only here incase something goes awry down the line and I need verbose error checking.*/
                func_index++;
            }
            switch(toks[i]) {
                case COMMENT:
                    printf("comment found\n");
                    goto grab_new_line;
                case FUNC_DECLARATION:
                    func_declared_flag = 1;
                    break;
                case UNKNOWN_OPERATOR:
                    toks[i] = variable_consolidator(toks, i, token, &symbols);
                    break;
                case CONST_DECLARATION:

                default:
                    break;
            }
            /*printf("%d\n", toks[i]); I don't wanna delete this for debug purposes, but its not necessary right now*/ /* Hyper-verbose error checking */
            i++;
            token1 = strtok(NULL, " \t\r\n");
        }
    }
    for (int i = 0; i < symbols.function_index; i++) {
        evaluate(symbols.functions);
    }
    cleanse(fptr, token, buf, &symbols);
    return 0;
}
