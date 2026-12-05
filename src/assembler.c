#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "cpu.h"
#include "assembler_internal.h"
#include "array.h"
#include "isa.h"
#include "files.h"




static const struct instr_metadata instr_md_table[INSTR_END] = {
    [ADDI] = { "addi", { TK_REGISTER, TK_COMMA, TK_IMMEDIATE, TK_NEWLINE }, 4 },
    [ADD] = { "add", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [SUB] = { "sub", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [SW] = { "sw", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [LW] = { "lw", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_NEWLINE }, 4 },
    [JEQ] = { "jeq", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_COMMA, TK_IMMEDIATE, TK_NEWLINE }, 6 },
    [JLE] = { "jle", { TK_REGISTER, TK_COMMA, TK_REGISTER, TK_COMMA, TK_IMMEDIATE, TK_NEWLINE }, 6 },
    [JMP] = { "jmp", { TK_IMMEDIATE, TK_NEWLINE }, 2 },
    [KILL] = { "kill", {TK_NEWLINE}, 1},
};





Token get_token(unsigned char **cursor) {
    char *work_mem = (char*)*cursor;
    Token token;
    token.type = TK_BULLSHIT;

    bool reading_comment = false;
    for (;;work_mem++) {
        if (reading_comment == true) {
            if (*work_mem == '\r') break;
        }
        else {
            if (*work_mem == '#') reading_comment = true;
            else if (*work_mem != ' ') break;
        }

    }

    token.length = 1;
    for (;;token.length++) {
        char symbol = work_mem[token.length];
        if (isspace(symbol) || symbol == '\0' || symbol == ',') {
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
    else if (symbol == '\r' && lookahead == '\n') {
        token.type = TK_NEWLINE;
        token.length++;
    }
    // regs
    else if ((token.length == 2) && (symbol == 'x' || symbol == 'X') && (lookahead >= '0' && lookahead <= '7')) {
        token.type = TK_REGISTER;
        token.reg_number = lookahead - '0';
    }
    // immediate values 
    else if ((symbol >= '0' && symbol <= '9') || symbol == '-') {
        char *bad_addr;
        int tmp = (int)strtol(work_mem, &bad_addr, 0);
        if (bad_addr != work_mem && isspace(*bad_addr)) {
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

    *cursor = ((unsigned char*)work_mem + token.length);
    return token;
}


void init_parser_context(ParserContext *ctx, const wchar_t *filename, const wchar_t *dst_filename) {
    ctx->buffer_cursor = 0;
    ctx->current_column = 1;
    ctx->current_line = 1;
    ctx->stage = ST_FREE;

    // read and load .asm file into memory
    get_file(filename, &ctx->source, 'r');
    ctx->source.mapsize++;
    ctx->source_map = malloc(ctx->source.mapsize); // TODO: fix file size can exceed ad. memory range

    int read = read_file_into(&ctx->source, ctx->source_map, ctx->source.mapsize-1);
    ctx->source_map[read] = '\0';

    // prepare result binary file
    get_file(dst_filename, &ctx->dest, 'w');
}


void stage_free(ParserContext *ctx, Token *tk);
void stage_instr_fetch(ParserContext *ctx, Token *tk);
void stage_finish(ParserContext *ctx, Token *tk);
void make_instruction_binary(ParserContext *ctx);

void assemble(const wchar_t *filename, const wchar_t *dst_filename) {
    ParserContext *ctx = malloc(sizeof(ParserContext));
    init_parser_context(&ctx, filename, dst_filename);

    unsigned char *cursor = ctx->source_map;


    while (ctx->stage != ST_FINISH && ctx->stage != ST_ERROR) {
        Token tk = get_token(&cursor);
        ctx->current_column += tk.length;

        switch (ctx->stage) {
            case ST_FREE:
            stage_free(&ctx, &tk);
            break;

            case ST_INSTR_FETCH:
            stage_instr_fetch(&ctx, &tk);
            break;

            default:
            break;
            // case ST_FINISH:
            // stage_finish(&ctx, &tk);
            // break;
        }

        if (tk.type == TK_NEWLINE) {
            ctx->current_column = 1;
            ctx->current_line++;
        }

    }
    if (ctx->stage == ST_FINISH) {
        write_to_file(&ctx->dest, ctx->instruction_buffer, ctx->buffer_cursor);
        printf("File assembled successfully. Lines read: %d:%d\n", ctx->current_line, ctx->current_column);
    }
    else {
        printf("File assembly failed due to the error above.\n");
    }

    close_file(&ctx->source);
    free(ctx->source_map);
    close_file(&ctx->dest);
    free(ctx);
}


void stage_free(ParserContext *ctx, Token *tk) {
    if (tk->type == TK_INSTRUCTION) {
        ctx->stage = ST_INSTR_FETCH;
        ctx->target_instr = tk->instr_type;
        ctx->instr_tpl_step = 0;
        ctx->context_tk_length = 0;
    }
    else if (tk->type == TK_END) {
        ctx->stage = ST_FINISH;
    }
    else if (tk->type == TK_BULLSHIT) {
        ctx->stage = ST_ERROR;
        printf("Unidentified symbol at line %d:%d\n", ctx->current_line, ctx->current_column);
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
    printf("Instruction syntax error at line %d:%d\n", ctx->current_line, ctx->current_column);
    ctx->stage = ST_ERROR;
}


void stage_finish(ParserContext *ctx, Token *tk) {

}


void make_instruction_binary(ParserContext *ctx) {
    unsigned short buffer = 0;
    unsigned char bits_remaining = 16;

    bits_remaining -= 4;
    buffer |= (ctx->target_instr << bits_remaining);

    for (int i = 0; i < ctx->instr_tpl_step; i++) {
        Token *tok = &ctx->context_tokens[i];
        switch (tok->type) {
            case TK_REGISTER:
            bits_remaining -= 3;
            buffer |= (tok->reg_number << bits_remaining);
            break;

            case TK_IMMEDIATE:
            int compacted_int = tok->imm;
            compacted_int = (compacted_int << (32 - bits_remaining)) >> (32 - bits_remaining);

            if (compacted_int != tok->imm) {
                printf("Immediate overflow error at %d:%d. Should be +-%d\n", ctx->current_line, ctx->current_column, ((1U << (bits_remaining-1))));
                ctx->stage = ST_ERROR;
                return;
            }

            compacted_int &= ((1U << bits_remaining) - 1);
            buffer |= compacted_int;
            bits_remaining = 0;
            break;

            default:
            break;
        }
    }
    memcpy(ctx->instruction_buffer + ctx->buffer_cursor, &buffer, sizeof(unsigned short));
    ctx->buffer_cursor += sizeof(unsigned short);
}