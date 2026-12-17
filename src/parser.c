#include <stdio.h>

#include "parser.h"

#include "arena.h"
#include "error.h"

typedef struct {
    const char * file;
    int line;
} SrcInfo;

typedef struct Sexp Sexp;
struct Sexp {
    SrcInfo src;
    char * sym;
    char * str;
    double lit;
    Sexp * items;
    int len;
    int cap;
};

typedef struct {
    char * errmsg;
    const char * filepath;
    int line;
    char * start;
    char * ch;
    char * end; /*exclusive*/
} Parser;

error parser_init_with_file(Parser * p, Arena * a, const char * filepath);
error parser_parse(Parser * p, Arena * a, Sexp * out);

void parser_skip_whitespace(Parser * p) {
    while(isspace(*p->ch) && p->ch != p->end) {
        if(*p->ch == '\n') ++p->line;
        ++p->ch;
    }
}

char parser_peek(Parser * p) {
    if(p->ch < p->end) {
        return *(p->ch+1);
    }
    return EOF;
}


error parser_parse_string(Parser * p, Arena * a, char ** out) {
    static char buf[1024];
    char * bufptr, * bufend;
    assert(*p->ch == '"');
    ++p->ch;
    for(bufptr = buf, bufend = buf + sizeof(buf); p->ch != p->end && bufptr != bufend; ++p->ch) {
        if(*p->ch == '\n') ++p->line;
        if(*p->ch == '\\') {
            ++p->ch;
            if(*p->ch == '"') {
            } else if(*p->ch == '\\') {
            } else {
                p->errmsg = arena_sprintf(a, "Invalid character: %c", *p->ch);
                return ERR_INVALID_INPUT;
            }
        } 
        *bufptr = *p->ch;
    }
}

error parser_parse(Parser * p, Arena * a, Sexp * out) {
    Sexp parent;
    Sexp s;
    static char buf[1024];
    int i;
    if(!p || !out || !a || !p->out || !p->ch || !p->end) return ERR_INVALID_INPUT;
    while(p->ch < p->end) {
        parser_skip_whitespace(p);
        if(isalphanum(*p->ch)) {
            for(i = 0; p->ch != p->end && i+1 < sizeof(buf) && isalphanum(*p->ch); buf[i++] = *(p->ch++));
            assert(i < sizeof(buf));
            buf[i] = '\0';
            s.tok = arena_strdup(a, buf);
            if(!s.tok) return ERR_OUT_OF_MEMORY;
        } else if (*p->ch == '"') {
            ++p->ch;
            buf[0] = '"';
            for(i = 1; p->ch != p->end && i+1 < sizeof(buf) && *p->ch != '"'; buf[i++] = *(p->ch++));
            assert(i + 1 < sizeof(buf));
            ++p->ch;
            buf[i] = '"';
            buf[i+1] = '\0';
            s.tok = arena_strdup(a, buf);
            if(!s.tok) return ERR_OUT_OF_MEMORY;
        } else if(*p->ch == '{') {
            
        } else if(*p->ch == '}') {
            
        } else if(*p->ch == '\n' || *p->ch == ';') {
            
        }
    }
    return ERR_OK;
}

error parser_init_with_file(Parser * p, Arena * a, const char * filepath) {
    FILE * fp;
    char * buf;
    int filelen, read_bytes;

    if(!filepath) return ERR_INVALID_INPUT;
    fp = fopen(filepath, "rb");
    if(!fp) return ERR_NOT_FOUND;
    fseek(fp, 0, SEEK_END);
    filelen = ftell(fp);
    rewind(fp);
    buf = arena_alloc(a, filelen + 1);
    if(!buf) {
        fclose(fp);
        return ERR_OUT_OF_MEMORY;
    }
    read_bytes = fread(buf, 1, filelen, fp);
    buf[filelen] = '\0';
    fclose(fp);
    if(read_bytes != filelen) return ERR_IO_FAILURE;
    p->filepath = arena_strdup(filepath);
    p->line = 0;
    p->start = buf;
    p->ch = buf;
    p->end = buf + filelen;
    return ERR_OK;
}



