
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "lib.h"

struct symtable * symtable_new()
{
    
    struct symtable * t = malloc(sizeof(struct symtable));
    t->capacity = 1024;
    t->symbols = malloc(t->capacity*sizeof(struct symbol));
    t->temporary = 4;
    t->temporaryf = 4;
    t->size = 0;

    // nb de const float
    t->nfloat = 0;

    // nb de string
    t->nstr = 0;
    // nb de boucle dans le programme
    t->nDOM = 0;
    // nb de section dom
    t->tDOM = 0;
    // nb de dom au début
    t->aDOM = 0;

    // nb de COND
    t->nCOND = 0;

    // nb de section ARGS
    t->nARG = 0;

    // nb de section LOC
    t->nLOC = 0;

    // nb de printTab
    t->nPrintTab = 0;

    t->suffix = "unknown";


    

    // On créer le int 0 au début // p-t inutile a test
    struct symbol *s1 = &(t->symbols[t->size]);
    s1->kind = CONST_INT;
    s1->ivalue = 0;
    s1->fvalue = -1;
    ++(t->nint);
    ++ (t->size);

    // On créer le float 0 au début // p-t inutile a test
    struct symbol *s = &(t->symbols[t->size]);
    s->kind = CONST_FLOAT;
    s->fvalue = 0.0;
    s->ivalue = -1;
    // numéro du float
    s->pseudo = t->nfloat;
    ++ (t->nfloat);
    ++ (t->size);


    return t;
}

static void symtable_grow(struct symtable * t) 
{
    t->capacity += 1024;
    t->symbols = realloc(t->symbols,t->capacity*sizeof(struct symbol));
    if(t->symbols == NULL) 
    {
      fprintf(stderr,"Error attempting to grow symbol table (actual size is %d)\n",t->size);
        exit(1);
    }
}


void define_suffix(struct symtable * t,const char* suffix){

    t->suffix = malloc(strlen(suffix) + 1);  // +1 pour le caractère nul
    if (t->suffix == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire pour t->suffix\n");
        exit(1);
    }
    strcpy(t->suffix,suffix);
}


struct symbol * symtable_float(struct symtable * t, float v) 
{
    unsigned int i;
    for ( i=0 ; i<t->size && t->symbols[i].fvalue != v; i++ );
    if(i==t->size)
    {
        
        if(t->size==t->capacity)
          symtable_grow(t);
        struct symbol *s = &(t->symbols[t->size]);
        s->kind = CONST_FLOAT;
        s->fvalue = v;
        s->pseudo = t->nfloat;
        ++ (t->nfloat);
        ++ (t->size);
        return s;
    }
    else 
    {
        return &(t->symbols[i]);
    }
}

struct symbol * symtable_int(struct symtable * t, long int v)  
{
    unsigned int i;
    for (i = 0; i < t->size && t->symbols[i].ivalue != v; i++);
    if (i == t->size)
    {
        if (t->size == t->capacity)
            symtable_grow(t);
        
        struct symbol *s = &(t->symbols[t->size]);
        s->kind = CONST_INT;
        s->ivalue = v;
        ++(t->nint);
        ++(t->size);
        return s;
    }
    else 
    {   
        return &(t->symbols[i]);
    }
}

struct symbol * symtable_get(struct symtable * t, const char * id) 
{
    unsigned int i;
    for ( i=0 ; i<t->size && strcmp(t->symbols[i].name,id) != 0; i++ );
    if(i<t->size)
      return &(t->symbols[i]);
    return NULL;
}

struct symbol * symtable_getindice(struct symtable * t, const char * id) 
{

    const char *suffix = t->suffix;

    size_t len1 = strlen(id);
    size_t len2 = strlen(suffix);
    char *result = malloc(len1 + len2 + 1);  // +1 pour le caractère nul

    if (result == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(1);
    }

    strcpy(result, id);
    strcat(result, suffix);


    unsigned int i;
    for ( i=0 ; i<t->size && strcmp(t->symbols[i].indice_name,result) != 0; i++ );
    if(i<t->size)
      return &(t->symbols[i]);
    return NULL;
}

struct symbol * symtable_getstr(struct symtable * t, const char * str) 
{
    unsigned int i;
    for ( i=0 ; i<t->size && strcmp(t->symbols[i].name,str) != 0; i++ );
    if(i<t->size)
      return &(t->symbols[i]);
    return NULL;
}

struct symbol * symtable_getfnum(struct symtable * t, float val) 
{
    unsigned int i;
    for ( i=0 ; i<t->size && t->symbols[i].fvalue != val; i++ );
    if(i<t->size)
      return &(t->symbols[i]);
    return NULL;
}


struct symbol * symtable_putf(struct symtable * t, const char * id) 
{
    if(t->size==t->capacity)
      symtable_grow(t);
    struct symbol *s = &(t->symbols[t->size]);
    strcpy(s->name,id);

    s->kind = FLOTANT;
    s->fvalue = 0.0;
    
    printf("%s: .float %f\n",id, s->fvalue);
    ++ (t->size);
    return s;
}

struct symbol * symtable_puti(struct symtable * t, const char * id) 
{
    if(t->size==t->capacity)
      symtable_grow(t);
    struct symbol *s = &(t->symbols[t->size]);
    strcpy(s->name,id);

    s->kind = INT;
    s->ivalue = 0;
    
    printf("%s: .word %d\n",id, s->ivalue);
    ++ (t->size);
    return s;
}

struct symbol * symtable_putindice(struct symtable * t, const char * id, struct symbol* s1, struct symbol* s2) 
{
    if(t->size==t->capacity)
      symtable_grow(t);
    struct symbol *s = &(t->symbols[t->size]);

    const char *suffix = t->suffix;

    size_t len1 = strlen(id);
    size_t len2 = strlen(suffix);
    char *result = malloc(len1 + len2 + 1);  // +1 pour le caractère nul

    if (result == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(1);
    }

    strcpy(result, id);
    strcat(result, suffix);

    strcpy(s->name,id);

    
    strcpy(s->indice_name,result);
    

    s->kind = INDICE;
    s->ivalue = s1->ivalue;
    
    s->maxivalue = s2->ivalue;
    
    printf("%s: .word %d\n",result, s->ivalue);
    ++ (t->size);
    return s;
}

struct symbol * symtable_putftab(struct symtable * t, const char * id, const indice indice) 
{
    if(t->size==t->capacity)
      symtable_grow(t);
    struct symbol *s = &(t->symbols[t->size]);
    strcpy(s->name,id);

    s->kind = FTAB;
    s->fvalue = 0.0;
    
    

    int taille = 1;
    int i =0;
    while(indice[i].val != -1){
        taille = taille * indice[i].val;
        s->indice[i]->val = indice[i].val;
        strcpy(s->indice[i]->nom, indice[i].nom);
        i++;
    }
    s->indice[i]->val = -1;

    if(taille != 0){
        printf("%s: .float 0.0",id);
        for(int i=0; i<taille-1; i++){
            printf(", 0.0");
        }
        if(taille == 1){
            s->kind = FLOTANT;
        }
        printf("\n");
    }else{
        printf("%s: .word 0\n",id);

        printf("%s_i: .word 0\n",id);
        printf("%s_j: .word 0\n",id);
        printf("%s_k: .word 0\n",id);
        //printf("%s_l: .word 0\n",id);
        s->maxivalue = 1;
    }

    
    ++ (t->size);
    return s;
}




struct symbol * symtable_putempf(struct symtable * t, const char * id) 
{
    if(t->size==t->capacity)
      symtable_grow(t);
    struct symbol *s = &(t->symbols[t->size]);
    s->kind = FTEMP;
    strcpy(s->name,id);
    ++ (t->size);
    return s;
}

struct symbol * symtable_putstr(struct symtable * t, const char * str) 
{
    if(t->size==t->capacity)
      symtable_grow(t);
    struct symbol *s = &(t->symbols[t->size]);
    s->kind = STRING;
    strcpy(s->name,str);
    s->nbstr = t->nstr;
    ++ (t->size);
    ++ (t->nstr);
    return s;
}

struct symbol * symtable_putfonc(struct symtable * t, const char * str) 
{
    if(t->size==t->capacity)
      symtable_grow(t);
    struct symbol *s = &(t->symbols[t->size]);
    s->kind = FONCTION;
    strcpy(s->name,str);
    ++ (t->size);
    return s;
}

void init_dump(struct symtable * t)
{
    unsigned int i;
    for ( i=0 ; i<t->size; i++ )
    {
        if(t->symbols[i].kind == CONST_FLOAT)
            printf("MyFloat%ld: .float %f\n",t->symbols[i].pseudo, t->symbols[i].fvalue );
        if(t->symbols[i].kind == STRING)
            printf("MyString%ld: .asciiz %s\n",t->symbols[i].nbstr, t->symbols[i].name );
            
    }
}

void symtable_dump(struct symtable *t){

    unsigned int i;
    // FLOTANT, INT, INDICE, TEMP, FTEMP, STRING, FTAB, CONST_FLOAT, CONST_INT, FONCTION
    
    fprintf(stderr,"SYMTABLE:----------\n");
    for ( i=0 ; i<t->size; i++ )
    {
      if(t->symbols[i].kind==FLOTANT)
        fprintf(stderr,"       %p = %f\n",&(t->symbols[i]),t->symbols[i].fvalue);
      if(t->symbols[i].kind==TEMP)
        fprintf(stderr,"       %p = %s\n",&(t->symbols[i]),t->symbols[i].name);
      if(t->symbols[i].kind==FTEMP)
        fprintf(stderr,"       %p = %s\n",&(t->symbols[i]),t->symbols[i].name);
      if(t->symbols[i].kind==STRING)
        fprintf(stderr,"       %p = %s\n",&(t->symbols[i]),t->symbols[i].name);
      if(t->symbols[i].kind==INT)
        fprintf(stderr,"       %p = %s\n",&(t->symbols[i]),t->symbols[i].name);
      if(t->symbols[i].kind==INDICE)
        fprintf(stderr,"       %p = %s\n",&(t->symbols[i]),t->symbols[i].indice_name);
      if(t->symbols[i].kind==FTAB)
        fprintf(stderr,"       %p = %s\n",&(t->symbols[i]),t->symbols[i].name);
      if(t->symbols[i].kind==FONCTION)
        fprintf(stderr,"       %p = %s\n",&(t->symbols[i]),t->symbols[i].name);
    }
    fprintf(stderr,"       ------------\n");
    
}

void symtable_free(struct symtable * t)
{
    free(t->symbols);
    free(t);
}

struct code * code_new()
{
    struct code * r = malloc(sizeof(struct code));
    r->capacity = 1024;
    r->quads = malloc(r->capacity*sizeof(struct quad));
    r->nextquad = 0;
    return r;
}

static void code_grow(struct code * c)
{
    c->capacity += 1024;
    c->quads = realloc(c->quads,c->capacity*sizeof(struct quad));
    if(c->quads == NULL) 
    {
      fprintf(stderr,"Error attempting to grow quad list (actual size is %d)\n",c->nextquad);
        exit(1);
    }
}

void gencode(struct code * c,
              enum quad_kind k,
              struct symbol * s1,
              struct symbol * s2,
              struct symbol * s3)
{
    
    if ( c->nextquad == c->capacity )
        code_grow(c);
    struct quad * q = &(c->quads[c->nextquad]);
    q->kind = k;
    q->sym1 = s1;
    q->sym2 = s2;
    q->sym3 = s3;
    ++ (c->nextquad);
    
}

struct symbol * symtable_putemp(struct symtable * t, const char * id) 
{
    if(t->size==t->capacity)
      symtable_grow(t);
    struct symbol *s = &(t->symbols[t->size]);


    s->kind = TEMP;
    strcpy(s->name,id);
    ++ (t->size);
    return s;
}

struct symbol *newtemp(struct symtable * t) 
{
  struct symbol * s;
  name_t name;

  if (t->temporary > 9) {
    t->temporary = 4; // Réinitialisation si besoin
  }

  sprintf(name, "t%d", t->temporary);
  s = symtable_putemp(t, name);

  ++(t->temporary);
  if (t->temporary > 9) {
    t->temporary = 4; // Réinitialisation après l'incrémentation
  }

  return s;
}

struct symbol *newtempf(struct symtable * t)
{
  struct symbol * s;
  name_t name;

  if (t->temporaryf > 30) {
    t->temporaryf = 4; // Réinitialisation si besoin
  }
  // Génération d'un temporaire flottant
  sprintf(name, "f%d", t->temporaryf); // Utilise t->temporaryf
  s = symtable_putempf(t, name);

  ++(t->temporaryf); // Incrémente uniquement pour les flottants
  if (t->temporaryf > 30) {
    t->temporaryf = 4; // Réinitialisation si besoin
  }
  return s;
}

/*
static void symbol_dump(struct symbol * s)
{
    switch ( s->kind )
    {
        case INAME:
            printf("%s",s->u.name);
            break;
        case FNAME:
            printf("%s",s->u.name);
            break;
        case TEMP:
            printf("%s",s->u.name);
            break;
        case FTEMP:
            printf("%s",s->u.name);
            break;
        case ICONST:
            printf("%s",s->u.name);
            break;
        case FCONST:
            printf("%s",s->u.name);
            break;
        case ENTIER:
            printf("%ld",s->u.ivalue);
            break;
        case FLOTANT:
            printf("%f",s->u.fvalue);
            break;
        default:
            break;
    }
*/

static void quad_dump(struct quad * q, struct symtable* t)
{   
    switch ( q->kind )
    {
        case ASSIGNATION:
            if(q->sym1->kind == FLOTANT){
                if (q->sym2->kind == CONST_FLOAT) {
                    symtable_float(t, q->sym2->fvalue);
                    printf("\tl.s $f1, MyFloat%ld #Stockage flottant dans $f1\n\n", q->sym2->pseudo);
                    printf("\ts.s $f1, %s\n", q->sym1->name);
                }
                else if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s #Stockage flottant dans $f1\n\n", q->sym2->name);
                    printf("\ts.s $f1, %s\n", q->sym1->name);
                }
                else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s\n", q->sym2->name);
                    printf("\ts.s $f1, %s\n", q->sym1->name);

                }
                else if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym2->ivalue);
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                    printf("\ts.s $f1, %s # Stocker le résultat dans %s\n", q->sym1->name, q->sym1->name);
                } 
                else if (q->sym2->kind == INT || q->sym2->kind == INDICE) {
                    printf("\tla $t1, $%s # Charger l'adresse de l'entier dans $t1\n", 
                        (q->sym2->kind == INDICE) ? q->sym2->indice_name : q->sym2->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                    printf("\ts.s $f1, %s # Stocker le résultat dans %s\n", q->sym1->name, q->sym1->name);
                } 
                else if (q->sym2->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f1 # Charger $t0 dans le registre flottant $f1\n", q->sym2->name);
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                    printf("\ts.s $f1, %s # Stocker le résultat dans %s\n", q->sym1->name, q->sym1->name);
                }
                else {
                    fprintf(stderr, "Type incompatible\n");
                    exit(1);
                }
            }
            else if (q->sym1->kind == INT || q->sym1->kind == INDICE) {
                if (q->sym2->kind == CONST_INT) {
                    printf("\tla $t0, %d\n", q->sym2->ivalue);
                }
                else if (q->sym2->kind == INT) {
                    printf("\tla $t1, %s # CHARGE L'ADRESSE $t1\n", q->sym2->name);
                    printf("\tlw $t0, 0($t1)\n");
                }
                else if (q->sym2->kind == TEMP) {
                    printf("\tmove $%s, $t0 #Stockage de la valeur de $t0 dans x\n\n", q->sym2->name);
                }else if(q->sym2->kind == INDICE){
                    printf("\tla $t1, %s # CHARGE L'ADRESSE $t1\n", q->sym2->indice_name);
                    printf("\tlw $t0, 0($t1)\n");

                }else if (q->sym2->kind == CONST_FLOAT || q->sym2->kind == FLOTANT || q->sym2->kind == FTEMP) {
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
                }
                if(q->sym1->kind == INT)
                    printf("\tsw $t0, %s\n", q->sym1->name);
                else
                    printf("\tsw $t0, %s\n", q->sym1->indice_name);
                
            }
            else {
                fprintf(stderr, "Type incompatible\n");
                exit(1);
            }
            break;

        case ASSIGNATION_PLUS:
            if (q->sym1->kind == FLOTANT) {
                printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);

                if (q->sym2->kind == CONST_FLOAT) {
                    symtable_float(t, q->sym2->fvalue);
                    printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
                } 
                else if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
                } 
                else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s # Stockage de la valeur temporaire flottante dans $f1\n", q->sym2->name);
                } 
                else if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym2->ivalue);
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == INT || q->sym2->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym2->kind == INDICE) ? q->sym2->indice_name : q->sym2->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f1 # Charger $t0 dans le registre flottant $f1\n", q->sym2->name);
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                }
                else {
                    fprintf(stderr, "Type incompatible\n");
                    exit(1);
                }

                printf("\tadd.s $f0, $f0, $f1 # Effectuer l'addition flottante\n");
                printf("\ts.s $f0, %s # Stocker le résultat dans %s\n", q->sym1->name, q->sym1->name);
            } 
            else if (q->sym1->kind == INT || q->sym1->kind == INDICE) {
                if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1) # Charger la valeur entière dans $t0\n");
                } else {
                    printf("\tla $t1, %s # Charger l'adresse de l'indice dans $t1\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1) # Charger la valeur entière dans $t0\n");
                }

                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Charger la constante entière dans $t1\n", q->sym2->ivalue);
                } 
                else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Charger l'adresse de l'entier dans $t2\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2) # Charger l'entier dans $t1\n");
                } 
                else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Charger l'adresse de l'indice dans $t2\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2) # Charger l'entier dans $t1\n");
                } 
                else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s # Stocker la valeur temporaire dans $t1\n", q->sym2->name);
                } 
                else {
                    fprintf(stderr, "Type incompatible\n");
                    exit(1);
                }
                printf("\tadd $t0, $t0, $t1 # Effectuer l'addition entière\n");
                if (q->sym1->kind == INT) {
                    printf("\tsw $t0, %s # Stocker le résultat dans %s\n", q->sym1->name, q->sym1->name);
                } else {
                    printf("\tsw $t0, %s # Stocker le résultat dans %s\n", q->sym1->indice_name, q->sym1->indice_name);
                }
            } 
            else {
                fprintf(stderr, "Type incompatible\n");
                exit(1);
            }
            break;


        case ASSIGNATION_MINUS:
            if(q->sym1->kind == FLOTANT){
                printf("\tl.s $f0, %s #Stockage flottant dans $f0\n\n", q->sym1->name);
                if (q->sym2->kind == CONST_FLOAT) {
                    symtable_float(t, q->sym2->fvalue);
                    printf("\tl.s $f1, MyFloat%ld #Stockage flottant dans $f1\n\n", q->sym2->pseudo);
                }
                else if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s #Stockage flottant dans $f1\n\n", q->sym2->name);
                }
                else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s # Stockage de la valeur temporaire flottante dans $f1\n", q->sym2->name);
                }
                else if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym2->ivalue);
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == INT || q->sym2->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym2->kind == INDICE) ? q->sym2->indice_name : q->sym2->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f1 # Charger $t0 dans le registre flottant $f1\n", q->sym2->name);
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                }
                else {
                    fprintf(stderr, "Type incompatible\n");
                    exit(1);
                }
                printf("\tsub.s $f0, $f0, $f1\n");
                printf("\ts.s $f0, %s\n", q->sym1->name);
            }
            else if (q->sym1->kind == INT || q->sym1->kind == INDICE) {
                if(q->sym1->kind == INT){
                    printf("\tla $t1, %s # CHARGE L'ADRESSE $t1\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                }else{
                    printf("\tla $t1, %s # CHARGE L'ADRESSE $t1\n", q->sym2->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                }
                
                if (q->sym2->kind == CONST_INT) {
                    symtable_int(t, q->sym2->ivalue);
                    printf("\tli $t1, %d #Stockage entier dans $t1\n\n", q->sym2->ivalue);
                }
                else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # CHARGE L'ADRESSE $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                }else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # CHARGE L'ADRESSE $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                }
                else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s # Stocker la valeur temporaire dans $t1\n", q->sym2->name);
                }else if (q->sym2->kind == CONST_FLOAT || q->sym2->kind == FLOTANT || q->sym2->kind == FTEMP) {
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
                }
                printf("\tsub $t0, $t0, $t1\n");
                if(q->sym1->kind == INT)
                    printf("\tsw $t0, %s\n", q->sym1->name);
                else
                    printf("\tsw $t0, %s\n", q->sym1->indice_name);
            }
            else {
                fprintf(stderr, "Type incompatible\n");
                exit(1);
            }
            break;

        case ASSIGNATION_TIMES:
            if(q->sym1->kind == FLOTANT){
                printf("\tl.s $f0, %s #Stockage flottant dans $f0\n\n", q->sym1->name);
                if (q->sym2->kind == CONST_FLOAT) {
                    symtable_float(t, q->sym2->fvalue);
                    printf("\tl.s $f1, MyFloat%ld #Stockage flottant dans $f1\n\n", q->sym2->pseudo);
                }
                else if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s #Stockage flottant dans $f1\n\n", q->sym2->name);
                }
                else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s # Stockage de la valeur temporaire flottante dans $f1\n", q->sym2->name);
                } else if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym2->ivalue);
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == INT || q->sym2->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym2->kind == INDICE) ? q->sym2->indice_name : q->sym2->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f1 # Charger $t0 dans le registre flottant $f1\n", q->sym2->name);
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                }
                else {
                    fprintf(stderr, "Type incompatible\n");
                    exit(1);
                }
                printf("\tmul.s $f0, $f0, $f1\n");
                printf("\ts.s $f0, %s\n", q->sym1->name);
            }
            else if (q->sym1->kind == INT || q->sym1->kind == INDICE) {
                if(q->sym1->kind == INT){
                    printf("\tla $t1, %s # CHARGE L'ADRESSE $t1\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                }else{
                    printf("\tla $t1, %s # CHARGE L'ADRESSE $t1\n", q->sym2->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                }
                
                if (q->sym2->kind == CONST_INT) {
                    symtable_int(t, q->sym2->ivalue);
                    printf("\tli $t1, %d #Stockage entier dans $t1\n\n", q->sym2->ivalue);
                }
                else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # CHARGE L'ADRESSE $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                }else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # CHARGE L'ADRESSE $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                }
                else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s # Stocker la valeur temporaire dans $t1\n", q->sym2->name);
                }else if (q->sym2->kind == CONST_FLOAT || q->sym2->kind == FLOTANT || q->sym2->kind == FTEMP) {
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
                }
                printf("\tmul $t0, $t0, $t1\n");
                if(q->sym1->kind == INT)
                    printf("\tsw $t0, %s\n", q->sym1->name);
                else
                    printf("\tsw $t0, %s\n", q->sym1->indice_name);
            }
            else {
                fprintf(stderr, "Type incompatible\n");
                exit(1);
            }
            break;

        case ASSIGNATION_DIVIDE:
            if(q->sym1->kind == FLOTANT){
                printf("\tl.s $f0, %s #Stockage flottant dans $f0\n\n", q->sym1->name);
                if (q->sym2->kind == CONST_FLOAT) {
                    symtable_float(t, q->sym2->fvalue);
                    printf("\tl.s $f1, MyFloat%ld #Stockage flottant dans $f1\n\n", q->sym2->pseudo);
                }
                else if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s #Stockage flottant dans $f1\n\n", q->sym2->name);
                }
                else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s # Stockage de la valeur temporaire flottante dans $f1\n", q->sym2->name);
                } 
                else if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym2->ivalue);
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == INT || q->sym2->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym2->kind == INDICE) ? q->sym2->indice_name : q->sym2->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f1 # Charger $t0 dans le registre flottant $f1\n", q->sym2->name);
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                }
                else {
                    fprintf(stderr, "Type incompatible\n");
                    exit(1);
                }
                printf("\tdiv.s $f0, $f0, $f1\n");
                printf("\ts.s $f0, %s\n", q->sym1->name);
            }
            else if (q->sym1->kind == INT || q->sym1->kind == INDICE) {
                if(q->sym1->kind == INT){
                    printf("\tla $t1, %s # CHARGE L'ADRESSE $t1\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                }else{
                    printf("\tla $t1, %s # CHARGE L'ADRESSE $t1\n", q->sym2->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                }
                
                if (q->sym2->kind == CONST_INT) {
                    symtable_int(t, q->sym2->ivalue);
                    printf("\tli $t1, %d #Stockage entier dans $t1\n\n", q->sym2->ivalue);
                }
                else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # CHARGE L'ADRESSE $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                }else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # CHARGE L'ADRESSE $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                }
                else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s # Stocker la valeur temporaire dans $t1\n", q->sym2->name);
                }else if (q->sym2->kind == CONST_FLOAT || q->sym2->kind == FLOTANT || q->sym2->kind == FTEMP) {
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
                }
                printf("\tdiv $t0, $t0, $t1\n");
                if(q->sym1->kind == INT)
                    printf("\tsw $t0, %s\n", q->sym1->name);
                else
                    printf("\tsw $t0, %s\n", q->sym1->indice_name);
            } 
            else {
                fprintf(stderr, "Type incompatible\n");
                exit(1);
            }
            break;
        case ASSIGNATION_ARRAYREF:
            //Chargement du flottant du tableau
            printf("\t#ASSIGNATION ARREYREF\n");
            printf("\t# Stocker la valeur flottante dans le tableau\n");
            if(q->sym2->kind == CONST_FLOAT){
                printf("\tl.s $f0, MyFloat%ld #Stockage flottant dans $f0\n\n",q->sym2->pseudo);
            } else if (q->sym2->kind == FLOTANT){
                printf("\tl.s $f0, %s #Stockage flottant dans $f1\n\n", q->sym2->name);
            } else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f0, $%s \n", q->sym2->name);
            }else if (q->sym2->kind == INT || q->sym2->kind == INDICE|| q->sym2->kind == CONST_INT || q->sym2->kind == TEMP){
                //Si dans ce if alors c'est un entier
                if (q->sym2->kind == INT){
                    printf("\tla $t0, %s #Stockage de l'adresse de l'entier dans $t0\n\n", q->sym2->name);
                    printf("\tlw $t0, 0($t0) #Stockage de l'entier dans $t0 à partir de son adresse\n");
                }else if (q->sym2->kind == INDICE){
                    printf("\tla $t0, %s #Stockage de l'adresse de l'entier dans $t0\n\n", q->sym2->indice_name);
                    printf("\tlw $t0, 0($t0) #Stockage de l'entier dans $t0 à partir de son adresse\n");
                } else if (q->sym2->kind == CONST_INT){
                    symtable_int(t, q->sym2->ivalue);
                    printf("\tli $t0, %d #Stockage entier dans $t0\n\n", q->sym2->ivalue);
                } else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym2->name);
                }
                //Partie conversion $t0 en float puis stockage, commune à tout les int
                printf("\t# Déplacer la valeur entière de $t0 vers le registre flottant $f0\n");
                printf("\tmtc1 $t0, $f0 # $f0 contient maintenant la valeur (bit-wise)\n");
                printf("\t# Convertir l'entier (bit-wise) en flottant (32 bits IEEE 754)\n");
                printf("\tcvt.s.w $f0, $f0    # $f0 contient maintenant 42.0 en flottant\n");
            }
            printf("\tswc1 $f0, 0($s1) #Stockage du flottant dans le tableau\n");
            printf("\t##\n");
            break;
        case ARRAYREF:
            printf("\t#ARRAYREF\n");
            //En mémoire : sym1 = id(du tableau) et sym2=indices entre crochets
            
            int nbLoop = 0;
            if(q->sym2 != NULL)
                nbLoop++;
            if(q->sym3 != NULL)
                nbLoop++;
            
            
            //Chargement de la valeur dans $t(i+1), ici 3 val max car on utilise $t5 pour les calculs
            if (nbLoop == 1){
                if (q->sym2->kind == CONST_INT){
                    printf("\t#Charger %d\n", q->sym2->ivalue);
                    printf("\tli $t%d, %d #Stockage entier dans $t0\n\n", 1,q->sym2->ivalue);
                } else{
                    printf("\t#Charger %s\n", q->sym2->indice_name);
                    printf("\tla $t0, %s #Stockage entier dans $t0\n\n", q->sym2->indice_name);
                    printf("\tlw $t%d, 0($t0) #$t0 = valeur de %s\n", 1, q->sym2->indice_name);
                }
            
                //offset += q->sym2->elist.ptr[i]
            }
            if (nbLoop == 2){
                if (q->sym2->kind == CONST_INT){
                    printf("\t#Charger %d\n", q->sym2->ivalue);
                    printf("\tli $t%d, %d #Stockage entier dans $t0\n\n", 1,q->sym2->ivalue);
                } else{
                    printf("\t#Charger %s\n", q->sym2->indice_name);
                    printf("\tla $t0, %s #Stockage entier dans $t0\n\n", q->sym2->indice_name);
                    printf("\tlw $t%d, 0($t0) #$t0 = valeur de %s\n", 1, q->sym2->indice_name);
                }
                if (q->sym3->kind == CONST_INT){
                    printf("\t#Charger %d\n", q->sym3->ivalue);
                    printf("\tli $t%d, %d #Stockage entier dans $t0\n\n", 2,q->sym3->ivalue);
                } else{
                    printf("\t#Charger %s\n", q->sym3->indice_name);
                    printf("\tla $t0, %s #Stockage entier dans $t0\n\n", q->sym3->indice_name);
                    printf("\tlw $t%d, 0($t0) #$t0 = valeur de %s\n", 2, q->sym3->indice_name);
                }
            
                //offset += q->sym2->elist.ptr[i]
            }
            
            //Ex formule de l'offset : i * size(j) + j*size(k) + k
            printf("\t# Calculer index global (dépendant des autres indices)\n");
            printf("\tli $t5, 0 #On initialise l'offset à 0\n");
            if (nbLoop==1){
                //Si on a que i, alors on ne se base que sur lui pour l'offset
                printf("\tmove $t5, $t%d # offset=i car que i\n", 1);
            } else{
                if (nbLoop==2){
                    //Ajout de i*max(j) à l'offset si j existe
                    printf("\tmul $t1, $t1, %d #Calcul et stockage de i*max_j+1 dans $t0\n", q->sym1->indice[1]->val);
                    printf("\tadd $t5, $t5, $t1 #offset += i*max_j\n");
                    //Si que i,j alors on finit avec un +j
                    printf("\tadd $t5, $t5, $t2 #offset += j\n");
                }else{
                    if (nbLoop==3){
                        //Ajout de i*(max_j+1)*(max_k+1) à l'offset comme j et k existent
                        printf("\tmul $t1, $t1, %d #Calcul et stockage de i*(max_j+1) dans $t0\n", q->sym1->indice[1]->val);
                        printf("\tmul $t1, $t1, %d #Calcul et stockage de i*(max_j+1)*(max_k+1) dans $t0\n", q->sym1->indice[2]->val);
                        printf("\tadd $t5, $t5, $t1 #offset += i*max_j*max_k\n");
                        //Ajout de j*max(k) à l'offset si k existe
                        printf("\tmul $t2, $t2, %d #Calcul et stockage de j*max_k+1 dans $t0\n", q->sym1->indice[2]->val);
                        printf("\tadd $t5, $t5, $t2 #offset += j*max_k\n");
                        //Si que i,j,k alors on finit avec un +k
                        printf("\tadd $t5, $t5, $t3 #offset += k\n");
                        /*
                        if (nbLoop>=4){
                            printf("\tmul $t3, $t3, %d #Calcul et stockage de k*max_l dans $t0\n", q->sym2->elist.ptr[3]->maxivalue);
                            printf("\tadd $t5, $t5, $t3 #offset += k*max_l\n");
                            if (nbLoop==4){
                                printf("\tadd $t5, $t5, $t4 #offset += l\n");
                            }
                        }*/
                    }
                }
            }

            
            ////////
            printf("\t#Calculer l'offset pour le tableau %s (*4 car un flottant occupe 4 octets)\n",q->sym1->name);
            printf("\tmul $t6, $t5, 4 # $t6 = (index global) * 4 (car un flottant occupe 4 octets)\n");
            printf("\tla $s1, %s # Charger l'adresse de base du tableau %s\n",q->sym1->name, q->sym1->name);
            printf("\tadd $s1, $s1, $t6 # $s1 = adresse de %s[index global]\n", q->sym1->name);
            //printf("\t# Convertir l'indice en flottant");
            //printf("\tmtc1 $t0, $f0 # Transférer i dans le registre flottant $f0");
            
            printf("\t##\n");
            break;
        case ADD:
            if ((q->sym1->kind == FLOTANT || q->sym1->kind == CONST_FLOAT || q->sym1->kind == FTEMP) || 
                (q->sym2->kind == FLOTANT || q->sym2->kind == CONST_FLOAT || q->sym2->kind == FTEMP)) {
                if (q->sym1->kind == FLOTANT) {
                    printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);
                } else if (q->sym1->kind == CONST_FLOAT) {
                    printf("\tl.s $f0, MyFloat%ld # Stockage flottant dans $f0\n", q->sym1->pseudo);
                } else if (q->sym1->kind == FTEMP) {
                    printf("\tmov.s $f0, $%s\n", q->sym1->name);
                } else if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym1->ivalue);
                    printf("\tmtc1 $t0, $f0 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
                } else if (q->sym1->kind == INT ||  q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym1->kind == INDICE) ? q->sym1->indice_name : q->sym1->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f0 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
                } 
                else if (q->sym1->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f0 # Charger $t0 dans le registre flottant $f0\n", q->sym1->name);
                    printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
                }
                if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
                } else if (q->sym2->kind == CONST_FLOAT) {
                    printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
                } else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s\n", q->sym2->name);
                }
                else if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym2->ivalue);
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == INT || q->sym2->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym2->kind == INDICE) ? q->sym2->indice_name : q->sym2->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f1 # Charger $t0 dans le registre flottant $f1\n", q->sym2->name);
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                }
                printf("\tadd.s $f2, $f0, $f1 # Addition des flottants\n");
                printf("\tmov.s $%s, $f2 # Stockage de la valeur de $f2 dans x\n", q->sym3->name);
            } else if ((q->sym1->kind == CONST_INT || q->sym1->kind == INT || q->sym1->kind == INDICE || q->sym1->kind == TEMP) &&
                    (q->sym2->kind == CONST_INT || q->sym2->kind == INT || q->sym2->kind == INDICE || q->sym2->kind == TEMP)) {
                if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Stockage entier dans $t0\n", q->sym1->ivalue);
                } else if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                }else if (q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Stockage entier dans $t1\n", q->sym2->ivalue);
                } else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                }else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s\n", q->sym2->name);
                }
                printf("\tadd $t0, $t0, $t1 # Addition des entiers\n");
                printf("\tmove $%s, $t0 # Stockage de la valeur de $t0 dans x\n", q->sym3->name);

            }else{
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
            }
            break;

        case SUB:
            if ((q->sym1->kind == FLOTANT || q->sym1->kind == CONST_FLOAT || q->sym1->kind == FTEMP) || 
                (q->sym2->kind == FLOTANT || q->sym2->kind == CONST_FLOAT || q->sym2->kind == FTEMP)) {
                if (q->sym1->kind == FLOTANT) {
                    printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);
                } else if (q->sym1->kind == CONST_FLOAT) {
                    printf("\tl.s $f0, MyFloat%ld # Stockage flottant dans $f0\n", q->sym1->pseudo);
                } else if (q->sym1->kind == FTEMP) {
                    printf("\tmov.s $f0, $%s\n", q->sym1->name);
                } 
                else if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym1->ivalue);
                    printf("\tmtc1 $t0, $f0 # Charger $t0 dans le registre flottant $f0\n");
                    printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
                } 
                else if (q->sym1->kind == INT || q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym1->kind == INDICE) ? q->sym1->indice_name : q->sym1->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f0 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
                } 
                else if (q->sym1->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f0 # Charger $t0 dans le registre flottant $f1\n", q->sym1->name);
                    printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
                }
                if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
                } else if (q->sym2->kind == CONST_FLOAT) {
                    printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
                } else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s\n", q->sym2->name);
                } 
                else if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym2->ivalue);
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == INT || q->sym2->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym2->kind == INDICE) ? q->sym2->indice_name : q->sym2->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == TEMP) {
                    printf("\tmtc1 $%s, $f1 # Charger $t0 dans le registre flottant $f1\n", q->sym2->name);
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                }
                printf("\tsub.s $f2, $f0, $f1 # Soustraction des flottants\n");
                printf("\tmov.s $%s, $f2 # Stockage de la valeur de $f2 dans x\n", q->sym3->name);
            } else if ((q->sym1->kind == CONST_INT || q->sym1->kind == INT || q->sym1->kind == INDICE || q->sym1->kind == TEMP) &&
                    (q->sym2->kind == CONST_INT || q->sym2->kind == INT || q->sym2->kind == INDICE || q->sym2->kind == TEMP)) {
                if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Stockage entier dans $t0\n", q->sym1->ivalue);
                } else if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                }else if (q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Stockage entier dans $t1\n", q->sym2->ivalue);
                } else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s\n", q->sym2->name);
                }
                printf("\tsub $t0, $t0, $t1 # Soustraction des entiers\n");
                printf("\tmove $%s, $t0 # Stockage de la valeur de $t0 dans x\n", q->sym3->name);
            }else{
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
            }
            break;

        case MUL:
            if ((q->sym1->kind == FLOTANT || q->sym1->kind == CONST_FLOAT || q->sym1->kind == FTEMP) || 
                (q->sym2->kind == FLOTANT || q->sym2->kind == CONST_FLOAT || q->sym2->kind == FTEMP)) {
                if (q->sym1->kind == FLOTANT) {
                    printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);
                } else if (q->sym1->kind == CONST_FLOAT) {
                    printf("\tl.s $f0, MyFloat%ld # Stockage flottant dans $f0\n", q->sym1->pseudo);
                } else if (q->sym1->kind == FTEMP) {
                    printf("\tmov.s $f0, $%s\n", q->sym1->name);
                }
                else if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym1->ivalue);
                    printf("\tmtc1 $t0, $f0 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
                } 
                else if (q->sym1->kind == INT || q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym1->kind == INDICE) ? q->sym1->indice_name : q->sym1->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f0 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
                } 
                else if (q->sym1->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f0 # Charger $t0 dans le registre flottant $f1\n", q->sym1->name);
                    printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
                }
                if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
                } else if (q->sym2->kind == CONST_FLOAT) {
                    printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
                } else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s\n", q->sym2->name);
                }
                else if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym2->ivalue);
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == INT || q->sym2->kind == INDICE) {
                    printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                        (q->sym2->kind == INDICE) ? q->sym2->indice_name : q->sym2->name);
                    printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                    printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                } 
                else if (q->sym2->kind == TEMP ) {
                    printf("\tmtc1 $%s, $f1 # Charger $t0 dans le registre flottant $f1\n", q->sym2->name);
                    printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
                }
                printf("\tmul.s $f2, $f0, $f1 # Multiplication des flottants\n");
                printf("\tmov.s $%s, $f2 # Stockage de la valeur de $f2 dans x\n", q->sym3->name);
            } else if ((q->sym1->kind == CONST_INT || q->sym1->kind == INT ||  q->sym1->kind == INDICE || q->sym1->kind == TEMP) &&
                    (q->sym2->kind == CONST_INT || q->sym2->kind == INT || q->sym2->kind == INDICE || q->sym2->kind == TEMP)) {
                if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Stockage entier dans $t0\n", q->sym1->ivalue);
                } else if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Stockage entier dans $t1\n", q->sym2->ivalue);
                } else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                }else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s\n", q->sym2->name);
                }
                printf("\tmul $t0, $t0, $t1 # Multiplication des entiers\n");
                printf("\tmove $%s, $t0 # Stockage de la valeur de $t0 dans x\n", q->sym3->name);
            }else{
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
            }
            break;

        case DIV:
            // Conversion du premier opérande en flottant si nécessaire
            if (q->sym1->kind == FLOTANT) {
                printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);
            } else if (q->sym1->kind == CONST_FLOAT) {
                printf("\tl.s $f0, MyFloat%ld # Stockage flottant dans $f0\n", q->sym1->pseudo);
            } else if (q->sym1->kind == FTEMP) {
                printf("\tmov.s $f0, $%s\n", q->sym1->name);
            } else if (q->sym1->kind == CONST_INT) {
                printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym1->ivalue);
                printf("\tmtc1 $t0, $f0 # Charger $t0 dans le registre flottant $f0\n");
                printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
            } else if (q->sym1->kind == INT || q->sym1->kind == INDICE) {
                printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                    (q->sym1->kind == INDICE) ? q->sym1->indice_name : q->sym1->name);
                printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                printf("\tmtc1 $t0, $f0 # Charger $t0 dans le registre flottant $f0\n");
                printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
            } else if (q->sym1->kind == TEMP) {
                printf("\tmtc1 $%s, $f0 # Charger $t0 dans le registre flottant $f0\n", q->sym1->name);
                printf("\tcvt.s.w $f0, $f0 # Convertir entier en flottant\n");
            }

            // Conversion du deuxième opérande en flottant si nécessaire
            if (q->sym2->kind == FLOTANT) {
                printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
            } else if (q->sym2->kind == CONST_FLOAT) {
                printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
            } else if (q->sym2->kind == FTEMP) {
                printf("\tmov.s $f1, $%s\n", q->sym2->name);
            } else if (q->sym2->kind == CONST_INT) {
                printf("\tli $t0, %d # Charger la constante entière dans $t0\n", q->sym2->ivalue);
                printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
            } else if (q->sym2->kind == INT || q->sym2->kind == INDICE) {
                printf("\tla $t1, %s # Charger l'adresse de l'entier dans $t1\n",
                    (q->sym2->kind == INDICE) ? q->sym2->indice_name : q->sym2->name);
                printf("\tlw $t0, 0($t1) # Charger l'entier dans $t0\n");
                printf("\tmtc1 $t0, $f1 # Charger $t0 dans le registre flottant $f1\n");
                printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
            } else if (q->sym2->kind == TEMP) {
                printf("\tmtc1 $%s, $f1 # Charger $t0 dans le registre flottant $f1\n", q->sym2->name);
                printf("\tcvt.s.w $f1, $f1 # Convertir entier en flottant\n");
            }

            // Division flottante
            printf("\tdiv.s $f2, $f0, $f1 # Division des flottants\n");
            printf("\tmov.s $%s, $f2 # Stockage de la valeur de $f2 dans x\n", q->sym3->name);
            break;
        case MOD:
            if ((q->sym1->kind == CONST_INT || q->sym1->kind == INT || q->sym1->kind == INDICE || q->sym1->kind == TEMP) &&
                (q->sym2->kind == CONST_INT || q->sym2->kind == INT || q->sym2->kind == INDICE || q->sym2->kind == TEMP)) {
                if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Stockage entier dans $t0\n", q->sym1->ivalue);
                } else if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Stockage entier dans $t1\n", q->sym2->ivalue);
                } else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s\n", q->sym2->name);
                }
                printf("\tdiv $t0, $t1 # Division entière\n");
                printf("\tmfhi $t0 # Récupération du reste de la division dans HI\n");
                printf("\tmove $%s, $t0 # Stockage du reste dans x\n", q->sym3->name);
            } else if ((q->sym1->kind == FLOTANT || q->sym1->kind == CONST_FLOAT || q->sym1->kind == FTEMP) ||
                    (q->sym2->kind == FLOTANT || q->sym2->kind == CONST_FLOAT || q->sym2->kind == FTEMP)) {
                printf("# Modulo non supporté pour les flottants\n");
            }else{
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
            }
            break;


        case CALL_SCANF:
            printf("\t#SCANF\n");
            if(q->sym1->kind == INT){
                printf("\tli $v0, 5\n");
                printf("\tsyscall\n");
                printf("\tsw $v0, %s\n",q->sym1->name);

            } else if(q->sym1->kind == INDICE){
                printf("\tli $v0, 5\n");
                printf("\tsyscall\n");
                printf("\tsw $v0, %s\n",q->sym1->indice_name);

            }else if(q->sym1->kind == FLOTANT){
                printf("\tli $v0, 6\n");
                printf("\tsyscall\n");
                printf("\ts.s $f0, %s\n",q->sym1->name);
            }
            printf("\t##\n");
            break;

        case CALL_PRINTF:
            printf("\t##PRINTF\n");

            printf("\tli $v0, 4\n");
            printf("\tla $a0, MyString%ld\n",q->sym1->nbstr);
            printf("\tsyscall\n"); 

            // on ajoute un saut de ligne apres
            printf("\tli $v0, 11\n");
            printf("\tli $a0, 10\n");
            printf("\tsyscall\n");

            printf("\t##\n");
            break;

        case CALL_PRINT:
            printf("\t#PRINT ");
            if(q->sym1->kind == INT){
            printf("INT\n");
            printf("\tlw $a0, %s\n",q->sym1->name);
            printf("\tli $v0, 1\n");
            printf("\tsyscall\n"); 

            // on ajoute un saut de ligne apres
            printf("\tli $v0, 11\n");
            printf("\tli $a0, 10\n");
            printf("\tsyscall\n"); 
            } else if(q->sym1->kind == INDICE){
            printf("INDICE\n");
            printf("\tlw $a0, %s\n",q->sym1->indice_name);
            printf("\tli $v0, 1\n");
            printf("\tsyscall\n"); 

            // on ajoute un saut de ligne apres
            printf("\tli $v0, 11\n");
            printf("\tli $a0, 10\n");
            printf("\tsyscall\n"); 
            }else if(q->sym1->kind == FLOTANT){
            printf("FLOTANT\n");
            printf("\tl.s $f12, %s\n",q->sym1->name);
            printf("\tli $v0, 2\n");
            printf("\tsyscall\n");

            // on ajoute un saut de ligne apres
            printf("\tli $v0, 11\n");
            printf("\tli $a0, 10\n");
            printf("\tsyscall\n"); 

            } else if(q->sym1->kind == FTAB){

                printf("FTAB\n");
                int nbLoop = 0;
                while (q->sym1->indice[nbLoop] != NULL && q->sym1->indice[nbLoop]->val >= 0){
                    nbLoop += 1;
                }
                //Le tableau a forcément une dim donc on définit au départ l'offsetMax sur la taille de la 1ère dim
                int offsetMax = q->sym1->indice[0]->val;
                printf("\t#Calcul de l'offset Max\n");


                if(q->sym1->indice[0]->val==0){
                printf("\tla $t0, %s_i #Charge l'adresse de i \n", q->sym1->name);
                printf("\tlw $s4, 0($t0) #On initialise l'offsetMax à la valeur de i\n");
                for (int i=1; i<nbLoop; i++){
                    if (i==1){
                        printf("\tla $t0, %s_j\n",q->sym1->name);
                        printf("\tlw $t1, 0($t0)\n");
                        printf("\tmul $s4, $s4, $t1\n #OffsetMax *= j\n");
                    } else if (i==2){
                        printf("\tla $t0, %s_k\n",q->sym1->name);
                        printf("\tlw $t1, 0($t0)\n");
                        printf("\tmul $s4, $s4, $t1\n #OffsetMax *= k\n");
                    } /*else if (i==3){
                        printf("\tla $t1, %s_l\n",q->sym1->name);
                        printf("\tmul $s4, $s4 %s_l\n", q->sym1->name);
                    }*/
                }

                } else{
                    for (int i=1; i<nbLoop; i++){
                        offsetMax = offsetMax*q->sym1->indice[i]->val;
                    }
                    printf("\tli $s4, %d\n",offsetMax);
                }
                

                

                //PRINT AVEC GENERATION ITERATIVES D'INSTRUCTION MIPS SI PROBLEMES D'ID
                /*
                int offsetActuel = 0;
                printf("\t#AFFICHAGE TABLEAU \n");
                printf("\tla $s1, %s # Charger l'adresse de base du tableau %s\n",q->sym1->name, q->sym1->name);
                for (int i=0; i<offsetMax; i++){
                    offsetActuel = i*4;
                    printf("\tli $t6, %d # $t6 = offset, #Stockage de l'offset pour la case du tableau actuelle à afficher (case %d)\n",offsetActuel, i);
                    //printf("\tjal function_stock_and_print_tab_with_$t6\n");
                    printf("\tla $s1, a # Charger l'adresse de base du tableau a\n");
                    printf("\tadd $s1, $s1, $t6 # $s1 = adresse de %s[index global]\n", q->sym1->name);
                    //AFFICHAGE DE LA CASE
                    printf("\tjal function_print_case_tab\n");
                    //Affichage de l'espace, si c'est le dernier caractère on en met pas
                    if (i!=offsetMax-1){
                        printf("\tjal function_print_espace\n");
                    }
                    if ((i+1)%20==0){
                        printf("\tli $v0, 11 # #Afficher un saut de ligne au bout du 20e élément du tableau à la même ligne : Syscall pour afficher un caractère\n");
                        printf("\tli $a0, 10 # Code ASCII pour saut de ligne\n");
                        printf("\tsyscall # Appeler le syscall\n");
                    }
                }
                //FINIR LA PARTIE A METTRE EN COMMENTAIRE ICI
                */
                ///*
                t->nPrintTab += 1;
                int idPrintTab = t->nPrintTab;
                
                printf("\t#AFFICHAGE TABLEAU \n");
                
                printf("\tmove $t0, $s4              # Réinitialiser le nombre d'éléments (exemple: 5)\n");
                printf("\tli $t6, 0 \n");

                if(q->sym1->indice[0]->val==0)
                    printf("\tlw $t4, %s           # Réinitialiser le pointeur à la base du tableau\n", q->sym1->name);
                else
                 printf("\tla $t4, %s           # Réinitialiser le pointeur à la base du tableau\n", q->sym1->name);

                printf("\tprint_loop%d:\n", idPrintTab);
                printf("\tbeq $t0, $zero, done%d     # Si tous les flottants sont affichés, terminer\n", idPrintTab);
                printf("\tl.s $f0, 0($t4)          # Charger un flottant du tableau\n");
                printf("\tmov.s $f12, $f0          # Déplacer le flottant dans $f12 pour l'affichage\n");
                printf("\tli $v0, 2                # Syscall pour afficher un flottant\n");

                

                printf("\tsyscall\n");
                printf("\tli $a0, 32\n");
                printf("\tli $v0, 11\n");
                printf("\tsyscall\n");
                printf("\taddiu $t4, $t4, 4        # Passer au prochain emplacement (4 octets)\n");
                printf("\tsubi $t0, $t0, 1         # Décrémenter le compteur\n");
                printf("\taddiu $t6, $t6, 1         # Incrémente le compteur\n");

                printf("\tbne $t6 20, finretour%d\n",idPrintTab);
                printf("\tli $a0, 10\n");
                printf("\tli $v0, 11\n");
                printf("\tsyscall\n");
                printf("\tli $t6 0\n");


                printf("\tfinretour%d:\n", idPrintTab);
                printf("\tj print_loop%d\n", idPrintTab);
                printf("\tdone%d:\n", idPrintTab);

                printf("\t#Afficher un saut de ligne à la fin\n");
                printf("\tli $v0, 11 # Syscall pour afficher un caractère\n");
                printf("\tli $a0, 10 # Code ASCII pour saut de ligne\n");
                printf("\tsyscall # Appeler le syscall\n");
            


            }else{
                fprintf(stderr,"Type de l'id %s, inconnue\n", q->sym1->name);
                exit(1);
            }
            printf("\t##\n");
            break;

        case DOM_FOR:
            
            if((t->nDOM) == (t->aDOM)){
                printf("\tjal end_dom%d\n",(t->tDOM)-1);
                printf("\tDomStart%d:\n",(t->tDOM)-1);
            }
            
            
            printf("\tli $t0, %d #Stockage entier dans $t0\n\n",q->sym2->ivalue);
            printf("\tla $t1, %s #Stockage entier dans $t1\n\n", q->sym1->indice_name);
            printf("\tsw $t0, 0($t1)\n");
            printf("\tjal StartLoop%d\n",t->nDOM);

            printf("\n\tIncrLoop%d:\n",t->nDOM);
            printf("\tla $t1, %s #Stockage entier dans $t1\n\n", q->sym1->indice_name);
            printf("\tlw $t0, 0($t1)\n");
            printf("\taddi $t0, $t0, 1\n");
            printf("\tsw $t0, 0($t1)\n");
            if(q->sym3->kind == CONST_INT){
                printf("\tble $t0, %d, start_rec%d\n",q->sym3->ivalue,(t->tDOM)-1);
            }else if(q->sym3->kind == INT){
                printf("\tla $t2, %s\n",q->sym3->name);
                printf("\tlw $t1, 0($t2)\n");
                printf("\tble $t0, $t1, start_rec%d\n",(t->tDOM)-1);
            }else if(q->sym3->kind == TEMP){
                printf("\tmove $t1, $%s\n", q->sym3->name);
                printf("\tble $t0, $t1, start_rec%d\n",(t->tDOM)-1);
            }


            printf("\n\tli $t0, %d #Stockage entier dans $t0\n\n",q->sym2->ivalue);
            printf("\tla $t1, %s #Stockage entier dans $t1\n\n", q->sym1->indice_name);
            printf("\tsw $t0, 0($t1)\n");

            if((t->nDOM) == (t->aDOM)){
                printf("\tjal end_rec%d\n",(t->tDOM)-1);
            }else{
                printf("\tjal IncrLoop%d\n", (t->nDOM)-1);
            }

            printf("\n\tStartLoop%d:\n",t->nDOM);
            if((t->nDOM) == (t->aDOM)){
                
            }

            (t->nDOM)++;
            

            break;

        case DOM_END:
            printf("\tjal start_rec%d\n",(t->tDOM)-1);

            printf("\n\tend_dom%d:\n",(t->tDOM)-1);
            printf("\tbeq $s2, 0 end_dom_op%d\n",(t->tDOM)-1);
            printf("\tjal end_dom_incr%d\n",(t->tDOM)-1);

            printf("\n\tend_dom_op%d:\n",(t->tDOM)-1);
            printf("\tli $s2, 1\n");
            printf("\tjal Op_start%d\n",(t->tDOM)-1);

            printf("\n\tend_dom_incr%d:\n",(t->tDOM)-1);
            printf("\tjal IncrLoop%d\n", (t->nDOM)-1);


            printf("\n\tstart_rec%d:\n",(t->tDOM)-1);
            break;

        case REC_END:
            printf("\tjal end_dom%d\n",(t->tDOM)-1);
            //printf("\tend_rec%d:\n",(t->tDOM)-1);
            break;

        case DOM_START:
            printf("\tjal DomStart%d\n",t->tDOM);
            printf("\tOp_start%d:\n",(t->tDOM));
            
            (t->aDOM) = (t->nDOM);
            (t->tDOM)++;
            break;

        case ARGS_START:
            printf("\tArgsStart%d:\n",t->nARG);
            (t->nARG)++;
            break;

        case LOC_START:
            printf("\tLocStart%d:\n",t->nLOC);
            
            (t->nLOC)++;
            break;

        case ID_FONC:
            
            printf("\tFonc_%s:\n",q->sym1->name);
            printf("\t li $s2, 0\n");
            printf("\tjal ArgsStart%d\n",t->nARG);
            printf("\tend_rec%d:\n",(t->tDOM));
            printf("\t li $s2, 0\n");
            printf("\tjal Fonc_%s_end\n",q->sym1->name);
            break;

        case MAIN:
            printf("\n\tMain:\n");
            printf("\tjal DomStart%d\n",t->nLOC);
            printf("\tend_rec%d:\n",(t->tDOM));
            printf("\tjal exit\n");
            break;
        
        case EXIT:
            printf("\n\texit:\n");
            printf("\t# Fin du programme\n");
    	    printf("\tli $v0, 10           # Exit syscall\n");
    	    printf("\tsyscall\n");
            //Fonctions essentielles :
            break;

        case GOTO_MAIN:
            printf("\tjal Main\n");
            break;

        case COND_GT:
            if ((q->sym1->kind == FLOTANT || q->sym1->kind == CONST_FLOAT || q->sym1->kind == FTEMP) && 
                (q->sym2->kind == FLOTANT || q->sym2->kind == CONST_FLOAT || q->sym2->kind == FTEMP)) {
                if (q->sym1->kind == FLOTANT) {
                    printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);
                } else if (q->sym1->kind == CONST_FLOAT) {
                    printf("\tl.s $f0, MyFloat%ld # Stockage flottant dans $f0\n", q->sym1->pseudo);
                } else if (q->sym1->kind == FTEMP) {
                    printf("\tmov.s $f0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
                } else if (q->sym2->kind == CONST_FLOAT) {
                    printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
                } else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s\n", q->sym2->name);
                }
                printf("\tc.le.s $f1, $f0 # Comparaison >\n");
                printf("\tbc1t cond_true%d # Si $f0 > $f1, cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            } else if ((q->sym1->kind == CONST_INT || q->sym1->kind == INT || q->sym1->kind == INDICE || q->sym1->kind == TEMP) &&
                    (q->sym2->kind == CONST_INT || q->sym2->kind == INT || q->sym2->kind == INDICE || q->sym2->kind == TEMP)) {
                if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Stockage entier dans $t0\n", q->sym1->ivalue);
                } else if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                }else if (q->sym1->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Stockage entier dans $t1\n", q->sym2->ivalue);
                } else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s\n", q->sym2->name);
                }
                printf("\tbgt $t0, $t1, cond_true%d  # Si $t0 == $t1, aller à cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            }else{
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
            }
            break;

        case COND_LT:
            if ((q->sym1->kind == FLOTANT || q->sym1->kind == CONST_FLOAT || q->sym1->kind == FTEMP) && 
                (q->sym2->kind == FLOTANT || q->sym2->kind == CONST_FLOAT || q->sym2->kind == FTEMP)) {
                if (q->sym1->kind == FLOTANT) {
                    printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);
                } else if (q->sym1->kind == CONST_FLOAT) {
                    printf("\tl.s $f0, MyFloat%ld # Stockage flottant dans $f0\n", q->sym1->pseudo);
                } else if (q->sym1->kind == FTEMP) {
                    printf("\tmov.s $f0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
                } else if (q->sym2->kind == CONST_FLOAT) {
                    printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
                } else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s\n", q->sym2->name);
                }
                printf("\tc.lt.s $f0, $f1 # Comparaison <\n");
                printf("\tbc1t cond_true%d # Si $f0 < $f1, cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            } else if ((q->sym1->kind == CONST_INT || q->sym1->kind == INT || q->sym1->kind == INDICE || q->sym1->kind == TEMP) &&
                    (q->sym2->kind == CONST_INT || q->sym2->kind == INT || q->sym2->kind == INDICE || q->sym2->kind == TEMP)) {
                if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Stockage entier dans $t0\n", q->sym1->ivalue);
                } else if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Stockage entier dans $t1\n", q->sym2->ivalue);
                } else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s\n", q->sym2->name);
                }
                printf("\tblt $t0, $t1, cond_true%d  # Si $t0 == $t1, aller à cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            }else{
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
            }
            break;

        case COND_LE:
            if ((q->sym1->kind == FLOTANT || q->sym1->kind == CONST_FLOAT || q->sym1->kind == FTEMP) && 
                (q->sym2->kind == FLOTANT || q->sym2->kind == CONST_FLOAT || q->sym2->kind == FTEMP)) {
                if (q->sym1->kind == FLOTANT) {
                    printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);
                } else if (q->sym1->kind == CONST_FLOAT) {
                    printf("\tl.s $f0, MyFloat%ld # Stockage flottant dans $f0\n", q->sym1->pseudo);
                } else if (q->sym1->kind == FTEMP) {
                    printf("\tmov.s $f0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
                } else if (q->sym2->kind == CONST_FLOAT) {
                    printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
                } else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s\n", q->sym2->name);
                }
                printf("\tc.le.s $f0, $f1 # Comparaison <=\n");
                printf("\tbc1t cond_true%d # Si $f0 <= $f1, cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            } else if ((q->sym1->kind == CONST_INT || q->sym1->kind == INT || q->sym1->kind == INDICE || q->sym1->kind == TEMP) &&
                    (q->sym2->kind == CONST_INT || q->sym2->kind == INT || q->sym2->kind == INDICE || q->sym2->kind == TEMP)) {
                if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Stockage entier dans $t0\n", q->sym1->ivalue);
                } else if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Stockage entier dans $t1\n", q->sym2->ivalue);
                } else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s\n", q->sym2->name);
                }
                printf("\tble $t0, $t1, cond_true%d  # Si $t0 == $t1, aller à cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            }else{
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
            }
            break;

        case COND_GE:
            if ((q->sym1->kind == FLOTANT || q->sym1->kind == CONST_FLOAT || q->sym1->kind == FTEMP) && 
                (q->sym2->kind == FLOTANT || q->sym2->kind == CONST_FLOAT || q->sym2->kind == FTEMP)) {
                if (q->sym1->kind == FLOTANT) {
                    printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);
                } else if (q->sym1->kind == CONST_FLOAT) {
                    printf("\tl.s $f0, MyFloat%ld # Stockage flottant dans $f0\n", q->sym1->pseudo);
                } else if (q->sym1->kind == FTEMP) {
                    printf("\tmov.s $f0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
                } else if (q->sym2->kind == CONST_FLOAT) {
                    printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
                } else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s\n", q->sym2->name);
                }
                printf("\tc.le.s $f1, $f0 # Comparaison >=\n");
                printf("\tbc1t cond_true%d # Si $f0 >= $f1, cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            } else if ((q->sym1->kind == CONST_INT || q->sym1->kind == INT || q->sym1->kind == INDICE || q->sym1->kind == TEMP) &&
                    (q->sym2->kind == CONST_INT || q->sym2->kind == INT || q->sym2->kind == INDICE || q->sym2->kind == TEMP)) {
                if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Stockage entier dans $t0\n", q->sym1->ivalue);
                } else if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Stockage entier dans $t1\n", q->sym2->ivalue);
                } else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s\n", q->sym2->name);
                }
                printf("\tbge $t0, $t1, cond_true%d  # Si $t0 == $t1, aller à cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            }else{
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
            }
            break;

        case COND_EQ:
            if ((q->sym1->kind == FLOTANT || q->sym1->kind == CONST_FLOAT || q->sym1->kind == FTEMP) && 
                (q->sym2->kind == FLOTANT || q->sym2->kind == CONST_FLOAT || q->sym2->kind == FTEMP)) {
                if (q->sym1->kind == FLOTANT) {
                    printf("\tl.s $f0, %s # Stockage flottant dans $f0\n", q->sym1->name);
                } else if (q->sym1->kind == CONST_FLOAT) {
                    printf("\tl.s $f0, MyFloat%ld # Stockage flottant dans $f0\n", q->sym1->pseudo);
                } else if (q->sym1->kind == FTEMP) {
                    printf("\tmov.s $f0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == FLOTANT) {
                    printf("\tl.s $f1, %s # Stockage flottant dans $f1\n", q->sym2->name);
                } else if (q->sym2->kind == CONST_FLOAT) {
                    printf("\tl.s $f1, MyFloat%ld # Stockage flottant dans $f1\n", q->sym2->pseudo);
                } else if (q->sym2->kind == FTEMP) {
                    printf("\tmov.s $f1, $%s\n", q->sym2->name);
                }
                printf("\tc.eq.s $f0, $f1 # Comparaison =\n");
                printf("\tbc1t cond_true%d # Si $f0 == $f1, cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            } else if ((q->sym1->kind == CONST_INT || q->sym1->kind == INT || q->sym1->kind == INDICE || q->sym1->kind == TEMP) &&
                    (q->sym2->kind == CONST_INT || q->sym2->kind == INT || q->sym2->kind == INDICE || q->sym2->kind == TEMP)) {
                if (q->sym1->kind == CONST_INT) {
                    printf("\tli $t0, %d # Stockage entier dans $t0\n", q->sym1->ivalue);
                } else if (q->sym1->kind == INT) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == INDICE) {
                    printf("\tla $t1, %s # Stockage entier dans $t0\n", q->sym1->indice_name);
                    printf("\tlw $t0, 0($t1)\n");
                } else if (q->sym1->kind == TEMP) {
                    printf("\tmove $t0, $%s\n", q->sym1->name);
                }
                if (q->sym2->kind == CONST_INT) {
                    printf("\tli $t1, %d # Stockage entier dans $t1\n", q->sym2->ivalue);
                } else if (q->sym2->kind == INT) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == INDICE) {
                    printf("\tla $t2, %s # Stockage entier dans $t1\n", q->sym2->indice_name);
                    printf("\tlw $t1, 0($t2)\n");
                } else if (q->sym2->kind == TEMP) {
                    printf("\tmove $t1, $%s\n", q->sym2->name);
                }
                printf("\tbeq $t0, $t1, cond_true%d  # Si $t0 == $t1, aller à cond_true\n",t->nCOND);
                printf("\tjal cond_false%d   # Sinon, sauter à cond_false\n",t->nCOND);
            }else{
                    fprintf(stderr,"Type incompatible\n");
                    exit(1);
            }
            break;

        case COND_TRUE:
            printf("\tcond_true%d:\n",t->nCOND);
            break;

        case COND_FALSE:
            printf("\tjal cond_end%d\n",t->nCOND);
            printf("\tcond_false%d:\n",t->nCOND);
            break;

        case COND_END:
            printf("\tcond_end%d:\n",t->nCOND);
            (t->nCOND)++;
            break;

        case CALL_FONC:
            printf("\tjal Fonc_%s\n",q->sym1->name);
            printf("\tFonc_%s_end:\n",q->sym1->name);
            break;

        case DECLARATION_TAB:
            
            printf("\tli $s3, 4\n");
            if(q->sym1->indice[0]->val != -1){


                printf("\tla $t1, %s\n", q->sym1->indice[0]->nom);
                printf("\tlw $t0, 0($t1)\n");
                printf("\tsw $t0, %s_i\n", q->sym1->name); 
                printf("\tmul $s3, $s3, $t0\n"); 

            }
            if(q->sym1->indice[1]->val != -1){


                printf("\tla $t2, %s\n", q->sym1->indice[1]->nom);
                printf("\tlw $t1, 0($t2)\n"); 
                printf("\tsw $t1, %s_j\n", q->sym1->name); 
                printf("\tmul $s3, $s3, $t1\n"); 

            }
            if(q->sym1->indice[2]->val != -1){

                printf("\tla $t3, %s\n", q->sym1->indice[2]->nom);
                printf("\tlw $t2, 0($t3)\n"); 
                printf("\tsw $t2, %s_k\n", q->sym1->name); 
                printf("\tmul $s3, $s3, $t2\n"); 

            }
                printf("\tmove $a0, $s3\n");
                printf("\tli $v0, 9\n");
                printf("\tsyscall\n");
                printf("\tsw $v0, %s\n",q->sym1->name);
                
            

            break;

        case ASSIGN_INDICE:
            printf("\t#ASSIGN\n");
            printf("\tla $t1 %s\n", q->sym1->name);
            printf("\tsw $%s, 0($t1)\n", q->sym3->name);
            break;

        case DOM_NOT:
            printf("\tDomStart%d:\n",t->tDOM-1);

            printf("\tjal start_rec%d\n",(t->tDOM)-1);

            printf("\n\tend_dom%d:\n",(t->tDOM)-1);
            printf("\tjal end_rec%d\n", (t->tDOM)-1);


            printf("\n\tstart_rec%d:\n",(t->tDOM)-1);
            break;

        default:
            break;
    }
}

void code_dump(struct code * c, struct symtable* t)
{
    unsigned int i;
    for ( i=0 ; i<c->nextquad ; i++ )
    {
        //printf("%4u | ",i);
        quad_dump(&(c->quads[i]), t);
        printf("\n");
    }
}

void code_free(struct code * c)
{
    free(c->quads);
    free(c);
}


////////////////////
//GENERATION DE CODE INTERMEDIAIRE
ListNode* creelist(int position) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    node->position = position;
    node->next = NULL;
    return node;
}

ListNode* concat(ListNode* list1, ListNode* list2) {
    if (!list1) return list2;
    ListNode* temp = list1;
    while (temp->next) {
        temp = temp->next;
    }
    temp->next = list2;
    return list1;
}

void complete(ListNode* list, int address, struct code* c) {
    ListNode* temp = list;
    while (temp) {
        c->quads[temp->position].address = address;
        temp = temp->next;
    }
}
/////////////////////