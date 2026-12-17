#include <stdio.h>

#include "parser.h"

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



