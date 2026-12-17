#ifndef PARSER_H
#define PARSER_H

#include "arena.h"
#include "error.h"

typedef struct {
    char * line_contents; /*text of the line it is defined on*/
    char * file;
    int line;
} SrcInfo;

typedef struct Sexp Sexp;
struct Sexp {
    SrcInfo src;
    char * tok;
    Sexp * items;
    int len;
    int cap;
};

typedef struct {
    const char * filepath;
    char * start;
    char * ch;
    char * end;
} Parser;

error parser_init_with_file(Parser * p, Arena * a, const char * filepath);
error parser_parse(Parser * p, Arena * a, Sexp * out);

void parser_skip_whitespace(Parser * p) {
    while((*p->ch == ' ' || *p->ch == '\t' || *p->ch == '\r') && p->ch != p->end) ++p->ch;
}

int parser_get_current_line(Parser * p) {
    int line = 1;
    char * ptr;
    for(ptr = p->start; ptr != p->ch; ++ptr) line += *ptr == '\n';
    return line;
}

char parser_prev(Parser * p) {
    if(p->ch > p->start) {
        return *(p->ch-1);
    }
    return EOF;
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

#endif /*PARSER_H*/
