#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "utils.h"
#include "http_response.h"
#include "calculation.h"

int calculation_parse_query(const HTTPRequest *request,
                            int *out_operand1, char *out_op_char, int *out_operand2) {
    int matched;
    char uri_buffer[URI_SIZE];

    if (!request || !out_operand1 || !out_op_char || !out_operand2 ||
        request->uri_len >= URI_SIZE) {
        return -1;
    }

    /* パスをnull終端の文字列にコピー */
    strncpy(uri_buffer, request->uri, request->uri_len);
    uri_buffer[request->uri_len] = '\0';

    matched = sscanf(uri_buffer, "/calc?query=%d%c%d",
                        out_operand1, out_op_char, out_operand2);
    if (matched != 3) {
        log_error("Failed to parse calc query: %s", uri_buffer);
        return -1;
    }
    if (strchr("+-*/", *out_op_char) == NULL) {
        log_error("Invalid operator: %c", *out_op_char);
        return -1;
    }

    return 0;
}

CalculationError calculation_compute(int operand1, char op_char, int operand2, int *result) {
    if (!result) {
        return CALCULATION_ERROR_INVALID_ARG;
    }

    switch (op_char) {
    case '+': {
        long long r = (long long)operand1 + operand2;
        if (r > INT_MAX || r < INT_MIN) {
            return CALCULATION_ERROR_OVERFLOW;
        }
        *result = (int)r;
        break;
    }
    case '-': {
        long long r = (long long)operand1 - operand2;
        if (r > INT_MAX || r < INT_MIN) {
            return CALCULATION_ERROR_OVERFLOW;
        }
        *result = (int)r;
        break;
    }
    case '*': {
        long long r = (long long)operand1 * operand2;
        if (r > INT_MAX || r < INT_MIN) {
            return CALCULATION_ERROR_OVERFLOW;
        }
        *result = (int)r;
        break;
    }
    case '/':
        if (operand2 == 0) {
            return CALCULATION_ERROR_DIV_ZERO;
        }
        if (operand1 == INT_MIN && operand2 == -1) {
            return CALCULATION_ERROR_OVERFLOW;
        }
        *result = operand1 / operand2;
        break;
    default:
        return CALCULATION_ERROR_INVALID_OP;
    }

    return CALCULATION_OK;
}

int calculation_handle_endpoint(const HTTPRequest *request,
                                char *response, size_t response_size) {
    int operand1, operand2;
    char op_char;
    int result;
    CalculationError calculation_error;

    if (calculation_parse_query(request, &operand1, &op_char, &operand2) != 0) {
        response_build_error(response, response_size, HTTP_BAD_REQUEST,
                           "Invalid query format. Use: /calc?query=<num><op><num>");
        return -1;
    }

    calculation_error = calculation_compute(operand1, op_char, operand2, &result);
    if (calculation_error != CALCULATION_OK) {
        switch (calculation_error) {
        case CALCULATION_ERROR_DIV_ZERO:
            response_build_error(response, response_size, HTTP_BAD_REQUEST,
                               "Division by zero");
            break;
        case CALCULATION_ERROR_INVALID_OP:
            response_build_error(response, response_size, HTTP_BAD_REQUEST,
                               "Invalid operator");
            break;
        case CALCULATION_ERROR_OVERFLOW:
            response_build_error(response, response_size, HTTP_INTERNAL_ERROR,
                               "Integer overflow");
            break;
        default:
            response_build_error(response, response_size, HTTP_INTERNAL_ERROR,
                               "Internal calculation error");
            break;
        }
        return -1;
    }

    response_build_success(response, response_size, result);
    return 0;
}
