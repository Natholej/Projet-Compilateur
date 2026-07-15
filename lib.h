

/* TABLE DES SYMBOLES */

typedef char name_t[100];

typedef struct {
        int val;
        name_t nom;
}indice[5];

typedef struct {
        struct symbol* ptr[5];  // Tableau statique de 5 pointeurs vers des symboles
    } elist;

struct symbol {
  enum {FLOTANT, INT, INDICE, TEMP, FTEMP, STRING, FTAB, CONST_FLOAT, CONST_INT, FONCTION} kind;
  
    name_t name;
    name_t indice_name;
    float fvalue;
    int ivalue;
    int maxivalue;

    // numéro du float
    long int pseudo;

    //numéro du string
    long int nbstr;

    elist elist;

    indice indice[5];
};

struct symtable {
    unsigned int capacity;
    unsigned int temporary; 
    unsigned int temporaryf; 
    unsigned int size;
    unsigned int nfloat;
    unsigned int nint;
    unsigned int nstr;
    struct symbol * symbols;
    unsigned int nDOM;
    unsigned int tDOM;
    unsigned int aDOM;
    unsigned int nCOND;
    unsigned int nARG;
    unsigned int nLOC;
    unsigned int nPrintTab;
    char * suffix;
    char * boucle;
};

struct symtable * symtable_new();

struct symbol * symtable_const(struct symtable * t, long int v);

struct symbol * symtable_float(struct symtable * t, float v);

struct symbol * symtable_int(struct symtable * t, long int v);

struct symbol * symtable_get(struct symtable * t, const char * s);

struct symbol * symtable_getindice(struct symtable * t, const char * s);

struct symbol * symtable_getstr(struct symtable * t, const char * s);

struct symbol * symtable_getfnum(struct symtable * t, float val);

struct symbol * symtable_putf(struct symtable * t, const char * s);

struct symbol * symtable_puti(struct symtable * t, const char * id);

struct symbol * symtable_putindice(struct symtable * t, const char * id, struct symbol* s1,struct symbol* s2);

struct symbol * symtable_putftab(struct symtable * t, const char * id, const indice indice);

struct symbol * symtable_putflot(struct symtable * t, const char * id, struct symbol* s1);

struct symbol * symtable_putstr(struct symtable * t, const char * str);

struct symbol * symtable_putfonc(struct symtable * t, const char * str);

void define_suffix(struct symtable * t,const char* suffix);


void symtable_dump(struct symtable * t);

void init_dump(struct symtable * t);

void symtable_free(struct symtable * t);


/* QUADRUPLETS ET CODE */

struct quad {
  enum quad_kind { DECLARATION,
                   CALL_PRINT, CALL_PRINTF, CALL_SCANF,CALL_FONC,
                   EXIT, ASSIGNATION, ASSIGNATION_PLUS,
                   ASSIGNATION_MINUS, ASSIGNATION_TIMES, ASSIGNATION_DIVIDE, DOM_FOR, DOM_END,DOM_START, REC_END, ID_FONC, MAIN, GOTO_MAIN,
                   ADD, SUB, MUL, DIV, MOD, ARRAYREF, ASSIGNATION_ARRAYREF,
                   COND_LT, COND_GT, COND_LE, COND_GE, COND_EQ, COND_TRUE, COND_FALSE, COND_END, LOC_START,
                   ARGS_START, DECLARATION_TAB, ASSIGN_INDICE, DOM_NOT} kind;
  struct symbol * sym1;
  struct symbol * sym2;
  struct symbol * sym3;
  int taille;
  float mat_tab[100];
  int l_mat;
  int address; //étiquette de branchement
};

struct code {
    unsigned int capacity;
    unsigned int nextquad;
    struct quad * quads;
};


struct code * code_new();

void gencode(struct code * c,
              enum quad_kind k,
              struct symbol * s1,
              struct symbol * s2,
              struct symbol * s3);


struct symbol *newtemp(struct symtable * t);
struct symbol *newtempf(struct symtable * t);

void code_dump(struct code * c, struct symtable* t);

void code_free(struct code * c);

/////////////////////////
//GENERATION DE CODE INTERMEDIAIRE
typedef struct ListNode {
    int position;
    struct ListNode* next;
} ListNode;

typedef struct Expression {
    ListNode* trueList;
    ListNode* falseList;
} Expression;

typedef struct Marker {
    int quad;
} Marker;

// Déclarations des fonctions
ListNode* creelist(int position);
ListNode* concat(ListNode* list1, ListNode* list2);
void complete(ListNode* list, int address, struct code* c);
///////////////////////////


