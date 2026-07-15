%{
    #include "corecC.h"
    extern void yyerror(const char *s);
    extern int yylex();

%}

%union {
    char* string;  // Pour les chaînes
    int entier;    // Pour les entiers
    double flottant; // Pour les flottants
    name_t strval;

    ListNode* lval; // Listes chainées pour DOMLIST, DOM
    int position; // Position dans la table des quadruplets (D)
    
    struct {
        struct symbol * ptr;
    } exprval;


    indice indice;

    elist elist;
}

/* Déclaration des terminaux */
%token <strval>ID <entier>ENTIER <flottant>FLOTTANT <strval>CHAINE
%token IN PROGRAMME Main DEF LOC_COLON DOM_COLON REC_COLON IN_COLON OUT_COLON INOUT_COLON READ PRINT PRINTSTR PERCENT LBRACK RBRACK LBRACE RBRACE LPAREN RPAREN COMMA SEMICOLON COLON ASSIGN EQ LE GE LT GT PLUS MINUS TIMES DIVIDE QUESTION DOTDOT


%type <indice> DLIST
%type <elist> ELIST
%type <exprval> F
%type <exprval> T
%type <exprval> E
%type <entier> OP
%type <entier> OPREL
%type <exprval> ARRAYREF

%type <position> D
%type <lval> DOM DOMLIST 


/* Précédence des opérateurs */
%left PLUS MINUS
%left TIMES DIVIDE PERCENT
%nonassoc LT GT LE GE EQ
%right ASSIGN



%%

PROG : PROGRAMME {
    gencode(CODE, GOTO_MAIN, NULL, NULL, NULL);
} ID LBRACE LFONC DEF Main {
    gencode(CODE, MAIN, NULL, NULL, NULL);

    define_suffix(SYMTAB,"Main");
} LBRACE {
    gencode(CODE, LOC_START, NULL, NULL, NULL);
}LOC {
    gencode(CODE, DOM_START, NULL, NULL, NULL);
}
DOM  
{

}
REC {
    gencode(CODE, REC_END, NULL, NULL, NULL);
} RBRACE RBRACE {
    gencode(CODE, EXIT, NULL, NULL, NULL);
}

LFONC : LFONC FONC
      |  ;

FONC : DEF ID {
    struct symbol * id = symtable_get(SYMTAB,$2);
    if ( id == NULL ){
            id = symtable_putfonc(SYMTAB,$2);
    }
    define_suffix(SYMTAB,id->name);
    gencode(CODE, ID_FONC, id, NULL, NULL);

} LBRACE{
    gencode(CODE, ARGS_START, NULL, NULL, NULL);
} ARGS {
    gencode(CODE, LOC_START, NULL, NULL, NULL);
} LOC{
    gencode(CODE, DOM_START, NULL, NULL, NULL);

} DOM {
    
} REC {
    gencode(CODE, REC_END, NULL, NULL, NULL);
} RBRACE; 

LOC : LOC_COLON LDECL
    | LOC_COLON 
    | ;

LDECL : LDECL COMMA DECL
      | DECL ;

DECL : ID {    

        struct symbol * id = symtable_get(SYMTAB,$1);
        if ( id == NULL ){
            id = symtable_puti(SYMTAB,$1);
        }
    
}
     | ID ASSIGN E {
        struct symbol * id = symtable_get(SYMTAB,$1);
        if ( id == NULL ){
            id = symtable_putf(SYMTAB,$1);
        }
            gencode(CODE, ASSIGNATION, id, $3.ptr, NULL); 
     }
     | ARRAY ;

ARRAY : LPAREN ID COMMA DLIST RPAREN {
        
        
        struct symbol * id = symtable_get(SYMTAB,$2);
        if ( id == NULL ){
            id = symtable_putftab(SYMTAB,$2,$4);
            if(id->maxivalue == 1){
                //fprintf(stderr,"test aloc dyna\n");
                gencode(CODE,DECLARATION_TAB,id,NULL,NULL);
            }
        }
}

DLIST : DLIST COMMA E {

        

        int i;
        for(i= 0 ; i<5 && $1[i].val != -1; i++){

            $$[i].val = $1[i].val;
            strcpy($$[i].nom, $1[i].nom);
        }

        // Ajouter la nouvelle valeur $3 si le tableau n'est pas plein
        if (i < 5) {
            $$[i].val = $3.ptr->ivalue;
            strcpy($$[i].nom, $3.ptr->name);
            $$[i+1].val = -1; // Marquer la fin du tableau avec -1
        } else {
            fprintf(stderr, "Erreur : tableau plein (5 éléments max).\n");
            exit(1);
        }
    
    

    
}
      | E  {

            $$[0].val = $1.ptr->ivalue;  // Initialiser le tableau avec la première valeur
            strcpy($$[0].nom, $1.ptr->name);
            $$[1].val = -1;  // Marquer la fin du tableau avec -1
        
    }

ARGS : LBRACK SECTIONARGS LARGS RBRACK
     | LBRACK RBRACK ;

LARGS : LARGS SEMICOLON SECTIONARGS
      | ;

SECTIONARGS : IN_COLON ARGLIST
            | OUT_COLON ARGLIST
            | INOUT_COLON ARGLIST ;

ARGLIST : ARGLIST COMMA ELTARG
        | ELTARG ;

ELTARG : ARRAY
       | ID {
        struct symbol * id = symtable_get(SYMTAB,$1);
        if ( id == NULL ){
            id = symtable_puti(SYMTAB,$1);
        }
       }

DOM : DOM_COLON DOMLIST {
    gencode(CODE, DOM_END, NULL, NULL, NULL);
}
    | DOM_COLON {gencode(CODE, DOM_NOT, NULL, NULL, NULL);}
    | /* epsilon */ {gencode(CODE, DOM_NOT, NULL, NULL, NULL);}

DOMLIST : DOMLIST COMMA D {
        ;
      }
        | D {
            ;
      };

D : ID IN LBRACK E DOTDOT E RBRACK {
            

            struct symbol * id = symtable_putindice(SYMTAB,$1,$4.ptr,$6.ptr);

    gencode(CODE, DOM_FOR, id, $4.ptr, $6.ptr);;
};

REC : REC_COLON BLOCKINST ;

BLOCKINST : LBRACE LISTEI RBRACE
          | I ;

LISTEI : LISTEI SEMICOLON I
       | I ;

I : COND
  | ARRAYREF OP ASSIGN E {gencode(CODE, ASSIGNATION_ARRAYREF, $1.ptr, $4.ptr, NULL);}
  | ID OP ASSIGN E {
    struct symbol * id = symtable_get(SYMTAB,$1);
    if ( id == NULL ){
        fprintf(stderr,"Unknown ID : %s\n", $1);
        exit(1);
    }else {
        if ($2 == 0) {
            gencode(CODE, ASSIGNATION, id, $4.ptr, NULL); 
        }
        else if ($2 == 1) {
            gencode(CODE, ASSIGNATION_PLUS, id, $4.ptr, NULL);
        } 
        else if ($2 == 2) {
            gencode(CODE, ASSIGNATION_MINUS, id, $4.ptr, NULL);
        } 
        else if ($2 == 3) {
            gencode(CODE, ASSIGNATION_TIMES, id, $4.ptr, NULL);
        } 
        else if ($2 == 4) {
            gencode(CODE, ASSIGNATION_DIVIDE, id, $4.ptr, NULL);
        }
    }
  }
  | CALL
  | READ LPAREN ID RPAREN {
        struct symbol * id = symtable_get(SYMTAB,$3);
        if ( id == NULL ){
            fprintf(stderr,"L'id n'éxiste pas %s\n", $3);
            exit(1);
        }else {
            gencode(CODE,CALL_SCANF,id,NULL,NULL);
        }
  }
  | PRINT LPAREN ID RPAREN {
        struct symbol * id = symtable_get(SYMTAB,$3);
        if ( id == NULL ){
            fprintf(stderr,"L'id n'éxiste pas %s\n", $3);
            exit(1);
        }else {
            if(id->kind == INDICE){
                id = symtable_getindice(SYMTAB,$3);
            }

            gencode(CODE,CALL_PRINT,id,NULL,NULL);
        }
  }
  | PRINT LPAREN CALL RPAREN
  | PRINT LPAREN PRECINST RPAREN
  | PRINTSTR LPAREN CHAINE RPAREN {
      struct symbol * str = symtable_getstr(SYMTAB,$3);
      if ( str == NULL )
            str = symtable_putstr(SYMTAB,$3);
      gencode(CODE,CALL_PRINTF,str,NULL,NULL);
  }

OP : PLUS {$$ = 1;}
   | MINUS {$$ = 2;}
   | TIMES {$$ = 3;}
   | DIVIDE {$$ = 4;}
   | /* epsilon */ {$$ = 0;} ;

CALL : ID LPAREN LCALL RPAREN {
    struct symbol * id = symtable_get(SYMTAB,$1);
        if(id != NULL){
            if(id->kind == FONCTION){
                gencode(CODE,CALL_FONC,id,NULL,NULL);
            }else{
                fprintf(stderr,"%s n'est pas une fonction\n", $1);
                exit(1);
            }
        }else{
            fprintf(stderr,"Fonction unknown %s\n", $1);
            exit(1);
        }
}
     | ID LPAREN RPAREN {
        struct symbol * id = symtable_get(SYMTAB,$1);
        if(id != NULL){
            if(id->kind == FONCTION){
                gencode(CODE,CALL_FONC,id,NULL,NULL);
            }else{
                fprintf(stderr,"%s n'est pas une fonction\n", $1);
                exit(1);
            }
        }else{
            fprintf(stderr,"Fonction unknown %s\n", $1);
            exit(1);
        }
     }

LCALL : LCALL COMMA CALL
      | LCALL COMMA PRECINST
      | CALL
      | PRECINST ;

PRECINST : PERCENT ENTIER ;

ARRAYREF : ID LBRACK ELIST RBRACK { 
    struct symbol * id = symtable_get(SYMTAB,$1);

    gencode(CODE, ARRAYREF, id, $3.ptr[0], $3.ptr[1]);

    if($3.ptr[0] != NULL)
    id->elist.ptr[0] =$3.ptr[0];
    if($3.ptr[1] != NULL)
    id->elist.ptr[1] =$3.ptr[1];
    $$.ptr = id;
    }

ELIST : ELIST COMMA E { 
    int i;
    for(i =0; i < 5 && $1.ptr[i] != NULL; i++){
        $$.ptr[i] = $1.ptr[i];
    }
    
    $$.ptr[i] = $3.ptr;
    
}
      | E {
        int i;
        for(i =0; i < 5; i++){
            $$.ptr[i] = NULL;
        }

        $$.ptr[i] = $1.ptr;
      }

E : E PLUS T {
        struct symbol * temp;
        if (($1.ptr->kind == CONST_FLOAT || $1.ptr->kind == FLOTANT || $1.ptr->kind == FTEMP) || ($3.ptr->kind == CONST_FLOAT || $3.ptr->kind == FLOTANT || $3.ptr->kind == FTEMP)) {
            temp = newtempf(SYMTAB);
        } else if (($1.ptr->kind == CONST_INT || $1.ptr->kind == INDICE || $1.ptr->kind == INT || $1.ptr->kind == TEMP) && ($3.ptr->kind == CONST_INT || $3.ptr->kind == INDICE || $3.ptr->kind == INT || $3.ptr->kind == TEMP)) {
            temp = newtemp(SYMTAB);
        }
        gencode(CODE, ADD, $1.ptr, $3.ptr, temp);
        $$.ptr = temp;
    }
  | E MINUS T {
        struct symbol * temp;
        if (($1.ptr->kind == CONST_FLOAT || $1.ptr->kind == FLOTANT || $1.ptr->kind == FTEMP) || ($3.ptr->kind == CONST_FLOAT || $3.ptr->kind == FLOTANT || $3.ptr->kind == FTEMP)) {
            temp = newtempf(SYMTAB);
        } else if (($1.ptr->kind == CONST_INT || $1.ptr->kind == INDICE || $1.ptr->kind == INT || $1.ptr->kind == TEMP) && ($3.ptr->kind == CONST_INT || $3.ptr->kind == INDICE || $3.ptr->kind == INT || $3.ptr->kind == TEMP)) {
            temp = newtemp(SYMTAB);
        }
        gencode(CODE, SUB, $1.ptr, $3.ptr, temp);
        $$.ptr = temp; 

        // TIBO c'est une petite modif pour que les boucle marche ca devrait pas faire bugger
        if($1.ptr->kind == INT && $3.ptr->kind == CONST_INT){
            gencode(CODE, ASSIGN_INDICE, $1.ptr, $3.ptr, temp);
            $$.ptr = $1.ptr;
        }
    }
  | MINUS E {
        struct symbol * temp;
        struct symbol * zero;
        if ($2.ptr->kind == CONST_FLOAT || $2.ptr->kind == FLOTANT || $2.ptr->kind == FTEMP) {
            temp = newtempf(SYMTAB);
            zero = symtable_float(SYMTAB, 0);
        } else if ($2.ptr->kind == CONST_INT || $2.ptr->kind == INDICE || $2.ptr->kind == INT || $2.ptr->kind == TEMP) {
            temp = newtemp(SYMTAB);
            zero = symtable_int(SYMTAB, 0);
        }
        gencode(CODE, SUB, zero, $2.ptr, temp);
        $$.ptr = temp;
    }
  | T { $$.ptr = $1.ptr;}

T : T TIMES F {
        struct symbol * temp;
        if (($1.ptr->kind == CONST_FLOAT || $1.ptr->kind == FLOTANT || $1.ptr->kind == FTEMP) || ($3.ptr->kind == CONST_FLOAT || $3.ptr->kind == FLOTANT || $3.ptr->kind == FTEMP)) {
            temp = newtempf(SYMTAB);
        } else if (($1.ptr->kind == CONST_INT || $1.ptr->kind == INDICE || $1.ptr->kind == INT || $1.ptr->kind == TEMP) && ($3.ptr->kind == CONST_INT || $3.ptr->kind == INDICE || $3.ptr->kind == INT || $3.ptr->kind == TEMP)) {
            temp = newtemp(SYMTAB);
        }
        gencode(CODE, MUL, $1.ptr, $3.ptr, temp);
        $$.ptr = temp; 
    }
  | T DIVIDE F {
        struct symbol * t = newtempf(SYMTAB);
        gencode(CODE, DIV, $1.ptr, $3.ptr, t);
        $$.ptr = t; 
    }
  | T PERCENT F {
        struct symbol * temp;
        if (($1.ptr->kind == CONST_FLOAT || $1.ptr->kind == FLOTANT || $1.ptr->kind == FTEMP) || ($3.ptr->kind == CONST_FLOAT || $3.ptr->kind == FLOTANT) || $3.ptr->kind == FTEMP) {
            temp = newtempf(SYMTAB);
        } else if (($1.ptr->kind == CONST_INT || $1.ptr->kind == INDICE || $1.ptr->kind == INT || $1.ptr->kind == TEMP) && ($3.ptr->kind == CONST_INT || $3.ptr->kind == INDICE || $3.ptr->kind == INT) || $3.ptr->kind == TEMP) {
            temp = newtemp(SYMTAB);
        }
        gencode(CODE, MOD, $1.ptr, $3.ptr, temp);
        $$.ptr = temp; 
    }
  | F  { $$.ptr = $1.ptr;}

F : LPAREN E RPAREN {
        // La valeur de l'expression entre parenthèses est directement propagée.
        $$.ptr = $2.ptr;
        if ($2.ptr == NULL) {
            fprintf(stderr, "Erreur : Expression non valide.\n");
            exit(1);
        }
    }
  | ID {
        struct symbol * id = symtable_get(SYMTAB,$1);
        if ( id == NULL ){
            fprintf(stderr,"Unknown ID : %s\n", $1);
            exit(1);
        }else {
            if(id->kind == INDICE){
                id = symtable_getindice(SYMTAB,$1);
            }

            $$.ptr = id;
        }
  }
  | CALL {;}
  | ARRAYREF {}
  | ENTIER { $$.ptr = symtable_int(SYMTAB,$1);}
  | FLOTTANT {$$.ptr = symtable_float(SYMTAB,$1);}

COND : E OPREL E{

    switch ($2){

        case 0:
            gencode(CODE,COND_LT,$1.ptr,$3.ptr,NULL);
            break;
        case 1:
            gencode(CODE,COND_GT,$1.ptr,$3.ptr,NULL);
            break;
        case 2:
            gencode(CODE,COND_LE,$1.ptr,$3.ptr,NULL);
            break;
        case 3:
            gencode(CODE,COND_GE,$1.ptr,$3.ptr,NULL);
            break;
        case 4:
            gencode(CODE,COND_EQ,$1.ptr,$3.ptr,NULL);
            break;
        default:
            break;
    }
    
} QUESTION{
    gencode(CODE,COND_TRUE,NULL,NULL,NULL);
} B{
    gencode(CODE,COND_FALSE,NULL,NULL,NULL);
} COLON B {
    gencode(CODE,COND_END,NULL,NULL,NULL);
}

B : BLOCKINST
  | /* epsilon */ ;

OPREL : LT { $$ = 0;}
      | GT { $$ = 1;}
      | LE { $$ = 2;}
      | GE { $$ = 3;}
      | EQ { $$ = 4;}

%%

void yyerror(const char* msg) {
    fprintf(stderr, "%s\n", msg);
}
