#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define RED_TEXT "\033[1;31m"
#define GREEN_TEXT "\033[1;32m"
#define BLUE_TEXT "\033[34m"
#define RESET_COLOR "\033[0m"
int nb_jobs = 5;

int nb_chiffres(int n){
    if(n==0){ return 1;}
    int res = 0;
    while(n>0){
        n=n/10;
        ++res;
    }
    return res;
}

char* chemin_tronque(char* path){
    char* new_path = malloc(25*(sizeof(char)+1));
    int debut = strlen(path)-22;
    char* chem = malloc(22*(sizeof(char)+1));
    strncpy(chem, path+debut, 22);
    strcat(new_path, "...");
    strcat(new_path, chem);
    free(chem);
}

char* maj_prompt(char* path, char* buffer){
    /* "[nb de jobs]path$ " + couleurs */
    /* 4 = "[]$ " */
    int taille_max_chemin = 30-4-nb_chiffres(nb_jobs);
    char* new_path = malloc(taille_max_chemin*(sizeof(char)+1));

    if(strlen(path)>taille_max_chemin){
        int debut = strlen(path)-(taille_max_chemin-3);
        char* chem = malloc((taille_max_chemin-3)*(sizeof(char)+1));
        strncpy(chem, path+debut, taille_max_chemin+3);
        strcat(new_path, "...");
        strcat(new_path, chem);
        free(chem);
    }

    else{
        strcpy(new_path, path);
    }
    
    strcpy(buffer, "[0]");
    strcat(buffer, new_path);
    strcat(buffer, "$ ");
    free(new_path);
    return buffer;
}

void affiche_prompt(){
    char* buffer2 = malloc(25*(sizeof(char)+1));
    char path[] = "/home/titi/pas/trop/long/mais/la/ca/depasse";
    printf("%s[%u]%s%s%s", 
            GREEN_TEXT, nb_jobs, 
            BLUE_TEXT, maj_prompt(&path/*construit_chemin()*/,buffer2),
            RESET_COLOR);
    free(buffer2);
}

int main(){
    char path[] = "/home/titi/pas/trop/long/mais/la/ca/depasse";
    printf("%lu\n", strlen(path));
    char buffer[] = "";
    affiche_prompt();
}