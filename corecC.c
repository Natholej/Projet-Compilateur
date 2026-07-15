
#include "corecC.h"


struct symtable *SYMTAB;
struct code *CODE;

void print_version() {
    fprintf(stderr,"Membres du projet:\nWEISS Quentin, OLEJNICZAK Nathan, GRIVEL Thibault\n");
}




int main(int argc, char *argv[]) {
    SYMTAB = symtable_new();
    CODE = code_new();

    int print_sym = 0;
    const char *output_file = "corec.asm";

    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "-version") == 0) {
                print_version();
            } else if (strcmp(argv[i], "-tos") == 0) {
                print_sym =1;
                
            } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
                output_file = argv[i+1];
                i++;
            }
        }
    }

    FILE *file = freopen(output_file, "w", stdout);
    if (file == NULL) {
        perror("Erreur lors de la redirection de la sortie standard");
        return 1;
    }
    printf(".data\n");
    printf("virgule: .asciiz \", \"\n");

    int r = yyparse();
    
    init_dump(SYMTAB);

    

    printf("\n.text \n\n");
    code_dump(CODE, SYMTAB);

    if(print_sym)
        symtable_dump(SYMTAB);

    symtable_free(SYMTAB);
    code_free(CODE);

    return r;
}


