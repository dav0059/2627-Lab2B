#define _GNU_SOURCE
#include <stdio.h> 
#include <stdlib.h> 
#include <assert.h> 
#include <string.h>  

typedef struct capit{
    char *nome; 
    char *nazione; 
    int kpop; 
    struct capit *left, *right; 
} capitale; 

void capitale_stampa(const capitale *c, FILE *f) 
{
    assert(c != NULL);
    assert(f != NULL);  
    fprintf(f, "nome :%s, popolazione: %d, nazione: %s \n", c -> nome, c -> kpop, c -> nazione); 
}

capitale *capitale_crea(const char *nome, const char *nazione, int kpop) 
{
    capitale *c = malloc(sizeof(*c)); 
    if(c == NULL){
        printf("fallimento nella allocazione della capitale %s\n", nome); 
        return NULL;
    } 
    c -> nome = strdup(nome); 
    c -> kpop = kpop; 
    c -> nazione = strdup(nazione); 
    c -> left = c -> right = NULL; 
    return c; 
}

void capitale_distruggi(capitale *c) 
{
    if(c == NULL) return; 
    capitale_distruggi(c -> left); 
    capitale_distruggi(c -> right); 
    free(c -> nome); 
    free(c -> nazione); 
    free(c);
}

//inserimento per numero di popolazione
capitale *capitale_inserisci(capitale *root, capitale *c)
{
    assert(c != NULL); 
    if(root == NULL) return c; 
    if(root -> kpop >= c -> kpop) 
        root -> left = capitale_inserisci(root -> left, c);
    else 
        root -> right = capitale_inserisci(root -> right, c); 
    return root;  
}

capitale *crea_abr(FILE *f)
{
    assert(f != NULL); 
    char *ln = NULL, *nome, *kpop, *nazione; 
    size_t sz = 0;
    capitale *root = NULL; 
    while(getline(&ln, &sz, f) != EOF) {
        nome = strtok(ln, ";\n");
        kpop = strtok(NULL, ";\n"); 
        nazione = strtok(NULL, ";\n"); 
        
        if(kpop == NULL) break; 
        char *endptr = NULL; 
        int n = strtol(kpop, &endptr, 10); 
        if(*endptr != '\0') {
            printf("%s\n", endptr); 
            if(ln != NULL)
                free(ln); //deallochiamo il buffer di getline    
            capitale_distruggi(root); //deallochiamo l'abr 
            return NULL; 
        }
        
        capitale *c = capitale_crea(nome, nazione, n);
        if(c == NULL) { //fallimento nell'allocazione del nodo
            if(ln != NULL) 
                free(ln); 
            capitale_distruggi(root); 
            return NULL; 
        }
        printf("inserita capitale :\n");
        capitale_stampa(c, stdout);  
        root = capitale_inserisci(root, c);  
    }
    free(ln); 
    return root; 
}

void stampa_abr_capitali(capitale *root)
{
    if(root != NULL) {
        stampa_abr_capitali(root -> left); 
        capitale_stampa(root, stdout); 
        stampa_abr_capitali(root -> right); 
    }
}

//compito 17/11/26 crea abr capitali sudAmerica
int main(int argc, char **argv) 
{
    if(argc < 2) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]); 
        return EXIT_FAILURE; 
    }

    FILE *f = fopen(argv[1], "r"); 
    if(f == NULL) {
        perror("errore apertura file"); 
        return EXIT_FAILURE; 
    }

    capitale *root = crea_abr(f);
    if(root == NULL) {
        perror("errore creazione ABR capitali"); 
        return EXIT_FAILURE; 
    }
    puts("---lista capitali ordinate per popolazione crescente---\n"); 
    stampa_abr_capitali(root); 
    capitale_distruggi(root); 
    if(fclose(f) == -1) {
        perror("errore chiusura file"); 
        return EXIT_FAILURE; 
    }
    return EXIT_SUCCESS; 
}
