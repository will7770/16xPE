#pragma once

#include "isa.h"
#include "files.h"

typedef enum {
    ST_FREE,
    ST_INSTR_FETCH,
    ST_ERROR,
    ST_FINISH
} PARSE_STAGE;



typedef enum {
    TK_INSTRUCTION,
    TK_REGISTER,
    TK_IMMEDIATE,
    TK_NEWLINE,
    TK_COMMA,
    TK_END,
    TK_BULLSHIT,
} TOKENTYPE;



struct instr_metadata {
    char name[10];
    TOKENTYPE template[6];
    int template_len;
};



typedef struct {
    TOKENTYPE type;
    union {
        int reg_number;
        int imm;
        INSTR instr_type;
    };

    int length;
} Token;



typedef struct {
    unsigned char instruction_buffer[ADDRESSABLE_MEM];
    int buffer_cursor;

    FileMap source, dest;
    unsigned char *source_map;

    PARSE_STAGE stage;

    INSTR target_instr;
    int instr_tpl_step;

    int current_line;
    int current_column;

    Token context_tokens[6];
    int context_tk_length;
} ParserContext;