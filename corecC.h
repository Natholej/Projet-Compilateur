#ifndef COREC_H
#define COREC_H
#include <stdio.h>
#include <stdlib.h>
#include "lib.h"
#include <string.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

extern struct symtable * SYMTAB;
extern struct code * CODE;

extern int yyparse();

#endif