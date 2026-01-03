/**
 * @file PraseJS.c
 * @author Nguyễn Trường Giang
 * @brief Define functions to prase sending and receiving JSON from UART module
 * @version 0.1
 * @date 2025-12-12
 *
 * @copyright Copyright (c) 2025
 *
 */
#include "PraseJS.h"

static void skip_whitespace(char **json) {
    while (isspace(**json))
	{
        (*json)++;
    }
}
static char *parse_string(char **json)
{
    skip_whitespace(json);
    if (**json == '\"')
		{
			(*json)++;
			const char *start = *json;
			while (**json != '\"' && **json != '\0') {
					(*json)++;
			}
			if (**json == '\"')
			{
				size_t length = *json - start; // 3
				char *str = (char *) malloc((length + 1) * sizeof(char));
				strncpy(str, start, length);
				str[length] = '\0';
				(*json)++;
				return str;
			}
    }
    return NULL;
}
static double parse_number(char **json) {
    skip_whitespace(json);
    char *end;
    double num = strtod(*json, &end);
    if (end != *json) {
        *json = end;
        return num;
    }
    return 0.0;
}
static JsonType parse_value(char **json)
{
	while (isspace(**json))
	{
		(*json)++;
	}
    switch (**json)
			{
        case '\"':
            return JSON_STRING;
        default:
            if (isdigit(**json) || **json == '-') {
                return JSON_NUMBER;
            }
						else
						{
                return NONE;
            }
    }
}
Key_Value *parse_json(char **json, size_t *NumberOfObject)
{
	if(*json!=NULL)
	{
		skip_whitespace(json);
		*NumberOfObject=0;
		if (**json == '{')
		{
			(*json)++;
			skip_whitespace(json);

			char *start =*json;
			while (*start != '}' && *start)
			{
				if(*start ==':') *NumberOfObject +=1;	//key:value
				start++;
			}
			Key_Value *data = (Key_Value*)malloc(*NumberOfObject*sizeof(Key_Value));
			if(!data) return NULL;
			memset(data, 0, *NumberOfObject * sizeof(Key_Value));
			for(size_t i=0;i<*NumberOfObject;i++)
			{
				skip_whitespace(json);
				if (**json == ',') {
					(*json)++;
				}
				skip_whitespace(json);

				char *key=parse_string(json);
				if (!key)
				{
					free_JSstring(&data,i);
					return NULL;
				}
				else
				{
					data[i].key = malloc(strlen(key)+1);
					if (data[i].key)
					{
						strcpy(data[i].key, key);
					}
					free(key);
				}
				// skip space + :
				skip_whitespace(json);
				if (**json == ':') {
					(*json)++;
				}
				skip_whitespace(json);

				JsonType typ=parse_value(json);
				if(typ==JSON_NUMBER)
				{
					data[i].digit_value=parse_number(json);
				}
				else if(typ==JSON_STRING)
				{
					char *val_src = parse_string(json);
					if(!val_src)
					{
						free_JSstring(&data,i);
						return NULL;
					}
					else
					{
						data[i].string_value = malloc(strlen(val_src)+1);
						if (data[i].string_value)
						{
							strcpy(data[i].string_value, val_src);
						}
						free(val_src);
					}
				}
				else
				{
					return NULL;
				}
			}
			return data;
		}
	}
	return NULL;
}
void free_JSstring(Key_Value **object, size_t len)
{
    if (object && *object)
    {
        for (size_t i = 0; i < len; i++)
        {
            free((*object)[i].key);
            free((*object)[i].string_value);
        }
        free(*object);
        *object = NULL;
    }
}

/*
void JSON_Processing(char *json)
{
	if(json !=NULL)
	{
		Key_Value *object=NULL;
		size_t len=0;
		object = parse_json(&json,&len);
    for(int i=0;i<len;i++)
    {
      if(strstr(object[i].key,"vel")!=NULL)
			{
					char *endptr;
					double temp = strtod(object[i].string_value,&endptr);
					desireValue.VelSP = temp *pi /30.0; 		// rad/s 435,7 = 4884
//					flag = VELOCITY;
			}
			else if(strstr(object[i].key,"pos")!=NULL)
			{
					char *endptr;
					desireValue.PosSP = strtod(object[i].string_value,&endptr);
//					flag = POSITION;
			}
			else if(strstr(object[i].key,"status")!=NULL)
			{
					if(strstr(object[i].string_value,"start")!=NULL)
					{
						BaseType_t pxHigherPriorityTaskWoken=pdFALSE;
						xEventGroupSetBitsFromISR(xEventUART,START_BIT,&pxHigherPriorityTaskWoken);
						portYIELD_FROM_ISR(pxHigherPriorityTaskWoken);
					}
					else if(strstr(object[i].string_value,"stop")!=NULL)
					{
						xEventGroupClearBitsFromISR(xEventUART,START_BIT);
						duty=0;
						desireValue.VelSP=0.0;
					}
			}
		}
    free_JSstring(&object,len);
	}
}*/