#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "cpu.h"
#include "assembler_internal.h"
#include "array.h"
#include "isa.h"
#include "files.h"
#include "utils.h"




static const struct instr_metadata instr_md_table[INSTR_END] = {
    [ADDI] = { "addi", { TK_REGISTER, TK_COMMA, TK_IMMEDIATE, TK_NEWLINE }, 4 },
    [ADD] = { "add", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [MUL] = { "mul", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [SUB] = { "sub", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [SW] = { "sw", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [LW] = { "lw", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [SB] = { "sb", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [LB] = { "lb", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [MOV] = { "mov", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [AND] = { "and", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [OR] = { "or", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [XOR] = { "xor", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [SLL] = { "sll", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [SRL] = { "srl", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [SRA] = { "srA", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [CMP] = { "cmp", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [JEQ] = { "jeq", { TK_LABEL, TK_NEWLINE }, 2 },
    [JLE] = { "jle", { TK_LABEL, TK_NEWLINE }, 2 },
    [JNE] = { "jne", { TK_LABEL, TK_NEWLINE }, 2 },
    [JL] = { "jl", { TK_LABEL, TK_NEWLINE }, 2 },
    [JSRA] = { "jsra", { TK_REGISTER, TK_COMMA, TK_LABEL, TK_NEWLINE }, 4 },
    [JRA] = { "jra", { TK_REGISTER, TK_NEWLINE }, 2 },
    [JMP] = { "jmp", { TK_LABEL, TK_NEWLINE }, 2 },
    [KILL] = { "kill", {TK_NEWLINE}, 1},
    [SYSCALL] = { "syscall", { TK_NEWLINE }, 1 },
};





Token get_token(unsigned char **cursor) {
    char *work_mem = (char*)*cursor;
    Token token;
    token.type = TK_BULLSHIT;

    // skip spaces and comments. freeze at first meaningful symbol pointing work_mem to it
    bool reading_comment = false;
    for (;;work_mem++) {
        if (reading_comment == true) {
            if (*work_mem == '\r' || *work_mem == '\n' || *work_mem == '\0') break;
        }
        else {
            if (*work_mem == '#') reading_comment = true;
            else if (*work_mem != ' ' && *work_mem != '\t') break;
        }

    }

    // count length by incrementing and stopping at next delimeter
    token.length = 0;
    for (;;token.length++) {
        char l_symbol = work_mem[token.length];
        if (isspace(l_symbol) || l_symbol == '\0' || l_symbol == ',' || l_symbol == '#') {
            if (token.length == 0) token.length++; // for single symbols
            break;
        }
    }

    char symbol = *work_mem;

    if (symbol == '\0') {
        token.type = TK_END;
        return token;
    }

    char lookahead = *(work_mem+1);
    if (symbol == ',') {
        token.type = TK_COMMA;
    }
    else if (symbol == '.') {
        token.type = TK_LABEL;
        token.label_hash = hash_string(work_mem + 1, token.length-1);
    }
    else if ((symbol == '\r' && lookahead == '\n') || symbol == '\n') {
        token.type = TK_NEWLINE;
    }
    // regs
    else if (symbol == 'x' || symbol == 'X') {
        char *bad_addr;
        int tmp = (int)strtol(work_mem+1, &bad_addr, 10);
        if (bad_addr != work_mem && (isspace(*bad_addr) || *bad_addr == '#' || *bad_addr == ',' || *bad_addr == '\0')) {
            token.type = TK_REGISTER;
            token.reg_number = tmp;
        }

    }
    // immediate values 
    else if ((symbol >= '0' && symbol <= '9') || symbol == '-') {
        char *bad_addr;
        int tmp = (int)strtol(work_mem, &bad_addr, 0);
        if (bad_addr != work_mem && (isspace(*bad_addr) || *bad_addr == '#' || *bad_addr == '\0')) {
            token.type = TK_IMMEDIATE;
            token.imm = tmp;
        }
    }
    // probably an instruction then
    else {
        for (int i = 0; i < INSTR_END; i++) {
            int len = strlen(instr_md_table[i].name);
            if (len == token.length && strncmp(work_mem, instr_md_table[i].name, token.length) == 0) {
                token.type = TK_INSTRUCTION;
                token.instr_type = i;
                break;
            }
        }
    }

    token.debug_address = (unsigned char*)work_mem;
    *cursor = ((unsigned char*)work_mem + token.length);
    return token;
}


void init_parser_context(ParserContext *ctx, const wchar_t *filename, const wchar_t *dst_filename) {
    ctx->buffer_cursor = 0;
    ctx->current_column = 0;
    ctx->current_line = 1;
    ctx->stage = ST_FREE;

    // read and load .asm file into memory
    get_file(filename, &ctx->source, 'r');
    ctx->source.mapsize += 16;
    ctx->source_map = malloc(ctx->source.mapsize); // TODO: fix file size can exceed ad. memory range

    int read = read_file_into(&ctx->source, ctx->source_map, ctx->source.mapsize-16);
    memset(&ctx->source_map[read], '\0', 16);

    // prepare result binary file
    get_file(dst_filename, &ctx->dest, 'w');

    ctx->label_records = array_create(sizeof(LabelRecord), 10);
    ctx->requesting_labels = array_create(sizeof(RequestLabel), 10);
}


void stage_free(ParserContext *ctx, Token *tk);
void stage_instr_fetch(ParserContext *ctx, Token *tk);
void stage_finish(ParserContext *ctx, Token *tk);
void make_instruction_binary(ParserContext *ctx);
bool correct_labels(ParserContext *ctx);

void assemble(const wchar_t *filename, const wchar_t *dst_filename) {
    ParserContext *ctx = malloc(sizeof(ParserContext));
    init_parser_context(ctx, filename, dst_filename);

    unsigned char *cursor = ctx->source_map;


    while (ctx->stage != ST_FINISH && ctx->stage != ST_ERROR) {
        Token tk = get_token(&cursor);
        ctx->current_column += tk.length;

        switch (ctx->stage) {
            case ST_FREE:
            stage_free(ctx, &tk);
            break;

            case ST_INSTR_FETCH:
            stage_instr_fetch(ctx, &tk);
            break;

            default:
            break;

        }

        if (tk.type == TK_NEWLINE) {
            ctx->current_column = 0;
            ctx->current_line++;
        }

    }
    if (ctx->stage == ST_FINISH) {
        if (correct_labels(ctx)) {
            write_to_file(&ctx->dest, ctx->instruction_buffer, ctx->buffer_cursor);
            printf("File assembled successfully. Lines read: %d:%d\n", ctx->current_line, ctx->current_column);
        }
        else printf("File assembly failed due to the error above.\n");
    }
    else {
        printf("File assembly failed due to the error above.\n");
    }

    close_file(&ctx->source);
    free(ctx->source_map);
    close_file(&ctx->dest);
    array_free(ctx->requesting_labels);
    array_free(ctx->label_records);
    free(ctx);
}


void stage_free(ParserContext *ctx, Token *tk) {
    if (tk->type == TK_INSTRUCTION) {
        ctx->stage = ST_INSTR_FETCH;
        ctx->target_instr = tk->instr_type;
        ctx->instr_tpl_step = 0;
    }
    else if (tk->type == TK_END) {
        ctx->stage = ST_FINISH;
    }
    else if (tk->type  == TK_LABEL) {
        LabelRecord rec = {.string_hash = tk->label_hash, .next_instruction_offset = ctx->buffer_cursor};
        array_push(ctx->label_records, rec);
    }
    else if (tk->type == TK_BULLSHIT) {
        ctx->stage = ST_ERROR;
        printf("Unidentified symbol at line %d:%d (near %.12s)\n", ctx->current_line, ctx->current_column, tk->debug_address);
    }
}


void stage_instr_fetch(ParserContext *ctx, Token *tk) {
    const struct instr_metadata *md = &instr_md_table[ctx->target_instr];

    bool last_instr = tk->type == TK_END? true : false;
    tk->type = last_instr? TK_NEWLINE : tk->type;

    if (tk->type == md->template[ctx->instr_tpl_step]) {
        ctx->context_tokens[ctx->instr_tpl_step] = *tk;
        ctx->instr_tpl_step++;

        if (ctx->instr_tpl_step == md->template_len) {
            ctx->stage = last_instr? ST_FINISH : ST_FREE;
            make_instruction_binary(ctx);
        }
        return;
    }
    printf("%s Instruction syntax error at line %d:%d (near %.12s)\n", md->name, ctx->current_line, ctx->current_column, tk->debug_address);
    ctx->stage = ST_ERROR;
}


void stage_finish(ParserContext *ctx, Token *tk) {

}


void make_instruction_binary(ParserContext *ctx) {
    unsigned short buffer = 0;
    unsigned char bits_remaining = 16;

    bits_remaining -= 5;
    buffer |= (ctx->target_instr << bits_remaining);

    for (int i = 0; i < ctx->instr_tpl_step; i++) {
        Token *tok = &ctx->context_tokens[i];
        switch (tok->type) {
            case TK_REGISTER:
            if (tok->reg_number == 0 && bits_remaining == 11) {
                printf("WARNING: you are trying to override the zero register at %d:%d. Make sure its worth it.\n", ctx->current_line, ctx->current_column);
            }
            if (tok->reg_number < 0 || tok->reg_number > 15) {
                printf("Register error at %d:%d. The registers range strictly from x0 to x15.\n", ctx->current_line, ctx->current_column);
                ctx->stage = ST_ERROR;
                return;
            }
            bits_remaining -= 4;
            buffer |= (tok->reg_number << bits_remaining);
            break;


            case TK_IMMEDIATE:
            short compacted_int = ((short)(tok->imm << (16 - bits_remaining))) >> (16 - bits_remaining);

            if (compacted_int != tok->imm) {
                printf("Immediate overflow error at %d:%d. Should be +-%d\n", ctx->current_line, ctx->current_column, ((1U << (bits_remaining-1)))-1);
                ctx->stage = ST_ERROR;
                return;
            }

            compacted_int &= ((1U << bits_remaining) - 1);
            buffer |= compacted_int;
            bits_remaining = 0;
            break;


            case TK_LABEL:
            RequestLabel req = {.string_hash = tok->label_hash, .parent_instruction_offset = ctx->buffer_cursor, 
                                .offset_in_instruction = 16 - bits_remaining, .line = ctx->current_line};
            array_push(ctx->requesting_labels, req);
            bits_remaining = 0;
            break;

            default:
            break;
        }
    }
    memcpy(ctx->instruction_buffer + ctx->buffer_cursor, &buffer, sizeof(unsigned short));
    ctx->buffer_cursor += sizeof(unsigned short);
}


bool write_label_data(unsigned char *instruction_buffer, LabelRecord *rec, RequestLabel *request) {
    unsigned short *destination = (unsigned short*)(instruction_buffer + request->parent_instruction_offset);
    char i_off = request->offset_in_instruction;

    short label_offset = rec->next_instruction_offset - request->parent_instruction_offset;
    short shifted = ((short)(label_offset << i_off) >> i_off);

    if (shifted != label_offset) {
        return false;
    }

    unsigned short buf = ((unsigned short)(label_offset << i_off) >> i_off);
    *destination |= buf;
    return true;
}


bool correct_labels(ParserContext *ctx) {
    ArrayHeader *requests_head = get_header(ctx->requesting_labels);
    ArrayHeader *records_head = get_header(ctx->label_records);

    bool found = false;
    for (int i = 0; i < requests_head->length; i++) {
        for (int a = 0; a < records_head->length; a++) {
            if (ctx->requesting_labels[i].string_hash == ctx->label_records[a].string_hash) {
                bool r = write_label_data(ctx->instruction_buffer, &ctx->label_records[a], &ctx->requesting_labels[i]);
                if (r == false) {
                    short max_offset = 1 << (16 - ctx->requesting_labels[i].offset_in_instruction - 1);
                    printf("Label on line %d cannot be reached, out of bounds. Maximum offset: +-%d\n", ctx->requesting_labels[i].line, max_offset-1);
                    return false;
                }
                found = true;
                break;
            }
        }
        if (!found) {
            printf("Label on line %d cannot be identified.\n", ctx->requesting_labels[i].line);
            return false;
        }
        found = false;
    }
    return true;
}