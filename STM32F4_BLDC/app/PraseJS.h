/**
 * @file PraseJS.h
 * @author Nguyễn Trường Giang
 * @brief Declare functions to prase sending and receiving JSON from UART module
 * @version 0.1
 * @date 2025-12-12
 *
 * @copyright Copyright (c) 2025
 *
 */
#ifndef PARSE_JS_H
#define PARSE_JS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <ctype.h>
#include <stdint.h>

typedef enum {
    JSON_STRING,
    JSON_NUMBER,
		NONE
} JsonType;

typedef struct 
{
	char *key;
	char *string_value;
	double digit_value;
}Key_Value;

Key_Value *parse_json(char **json,size_t *NumberOfObject);
void free_JSstring(Key_Value **object,size_t len);

#endif

