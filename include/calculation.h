#ifndef HTTP_SERVER_CALCULATION_H
#define HTTP_SERVER_CALCULATION_H

#include <stddef.h>
#include "http_request.h"

#define URI_SIZE 1024

typedef enum {
    CALCULATION_OK = 0,
    CALCULATION_ERROR_INVALID_ARG,  /* NULLポインタ等の不正な引数 */
    CALCULATION_ERROR_DIV_ZERO,     /* ゼロ除算 */
    CALCULATION_ERROR_OVERFLOW,     /* 整数オーバーフロー */
    CALCULATION_ERROR_INVALID_OP,   /* 不正な演算子 */
} CalculationError;

int calculation_parse_query(const HTTPRequest *request,
                            int *out_operand1, char *out_op_char, int *out_operand2);
CalculationError calculation_compute(int operand1, char op_char, int operand2, int *result);
int calculation_handle_endpoint(const HTTPRequest *request,
                                char *response, size_t response_size);

#endif /* HTTP_SERVER_CALCULATION_H */
