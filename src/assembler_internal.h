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
    TK_LABEL,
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
        unsigned long long label_hash;
    };
    unsigned char *debug_address;

    int length;
} Token;


typedef struct {
    unsigned long long string_hash;
    unsigned int next_instruction_offset;
} LabelRecord;


typedef struct {
    unsigned long long string_hash;
    unsigned int parent_instruction_offset;
    unsigned char offset_in_instruction;
    unsigned int line;
} RequestLabel;


typedef struct {
    unsigned char instruction_buffer[ADDRESSABLE_MEM];
    int buffer_cursor;

    LabelRecord *label_records;
    RequestLabel *requesting_labels;

    FileMap source, dest;
    unsigned char *source_map;

    PARSE_STAGE stage;

    INSTR target_instr;
    int instr_tpl_step;

    int current_line;
    int current_column;

    Token context_tokens[6];
} ParserContext;