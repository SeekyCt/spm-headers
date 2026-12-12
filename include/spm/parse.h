#pragma once

#include <common.h>

CPP_WRAPPER(spm::parse)

enum ParseValueType
{
    PARSE_VALUE_TYPE_STRING,
    PARSE_VALUE_TYPE_1,
    PARSE_VALUE_TYPE_INT,
    PARSE_VALUE_TYPE_FLOAT,
    PARSE_VALUE_TYPE_VEC3
};

void parseInit(const char * text, u32 length);
DECOMP_STATIC(const char * parse_getTag(const char * text, s32 startIdx, s32 endIdx))
bool parsePush(const char * tag);
void parsePop();
void parsePopNext();
bool parseGet1Next(s32 type, void * ret);
bool parseTagGet1(const char * tag, s32 type, void * ret);

CPP_WRAPPER_END()
