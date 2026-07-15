# Compilation COREC vers MIPS

Ce projet est un compilateur permettant de traduire des programmes écrits dans un langage inventé appelé **COREC** vers du langage assembleur **MIPS**.

## Objectifs

L'objectif principal est de fournir une chaîne de compilation complète (analyse lexicale, analyse syntaxique, génération de code intermédiaire, puis génération de code MIPS) pour le langage COREC.

## Contenu du Projet

Le compilateur s'appuie sur les outils standards `Lex` (ou `Flex`) et `Yacc` (ou `Bison`) et génère un fichier assembleur `.asm` exécutable sur un simulateur MIPS tel que SPIM ou MARS.

### Structure des fichiers

*   **`corecC.c`** : Fichier principal du compilateur (`main`). Gère les options de ligne de commande, appelle l'analyseur syntaxique, déclenche la génération du code MIPS et gère les fichiers de sortie.
*   **`lib.c`** et **`lib.h`** : Implémentent la table des symboles (variables, constantes, tableaux, fonctions, temporaires) et la liste des instructions intermédiaires (quadruplets). Contiennent également les fonctions de traduction de ces quadruplets vers les instructions MIPS correspondantes (fonctions `gencode` et `quad_dump`).
*   **`corec.l`** : Fichier de règles pour l'analyseur lexical (Lex/Flex). Reconnaît les mots-clés du langage COREC (prog, def, Main, Dom:, Rec:, etc.), les opérateurs, les entiers, les flottants et les chaînes de caractères.
*   **`corec.y`** : Fichier de grammaire pour l'analyseur syntaxique (Yacc/Bison). Définit la syntaxe du langage COREC, construit la table des symboles et génère le code intermédiaire via des actions sémantiques.
*   **`corec_debug.l`** (fourni pour référence) : Une version de l'analyseur lexical conçue pour afficher les tokens reconnus sur la sortie standard, utile pour le débogage.

## Utilisation

1.  **Compilation du compilateur :**
    Vous devrez d'abord générer les fichiers C à partir de `corec.l` et `corec.y`, puis compiler l'ensemble des sources C.
    *(Une commande typique serait : `flex corec.l`, `bison -d corec.y`, `gcc lex.yy.c corec.tab.c lib.c corecC.c -o corecc -ll`)*

2.  **Exécution du compilateur :**
    Une fois compilé, vous pouvez exécuter le compilateur sur un fichier source COREC.
    ```bash
    ./corecc < programme.corec
    ```

3.  **Options de ligne de commande :**
    *   `-o <fichier>` : Spécifie le nom du fichier assembleur de sortie (par défaut : `corec.asm`).
    *   `-tos` : Affiche la table des symboles sur la sortie d'erreur standard (stderr) après la compilation.
    *   `-version` : Affiche les membres du projet.

    Exemple avec options :
    ```bash
    ./corecc -tos -o resultat.asm < programme.corec
    ```

## Fonctionnalités du langage COREC supportées

D'après les fichiers d'analyse fournis, le compilateur gère :
*   Les types de base : entiers (`ENTIER`) et flottants (`FLOTTANT`).
*   Les opérations arithmétiques (`+`, `-`, `*`, `/`, `%`) et les affectations complexes (`+=`, `-=`, `*=`, `/=`).
*   Les expressions conditionnelles ternaires (style `cond ? vrai : faux`).
*   Les boucles définies par des domaines (`Dom:`) avec gestion des incrémentations.
*   La déclaration et la manipulation de tableaux multidimensionnels.
*   Les appels de fonctions avec arguments (`In:`, `Out:`, `Inout:`).
*   Les entrées/sorties via `read`, `print` et `printstr`.