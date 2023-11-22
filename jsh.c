#include "commandes_internes.h"
#include <readline/readline.h>
#include <readline/history.h>

#define RED_TEXT "\033[1;31m"
#define GREEN_TEXT "\033[1;32m"
#define BLUE_TEXT "\033[34m"
#define PURPLE_TEXT "\033[0;35m"
#define CYAN_TEXT "\033[36m"
#define RESET_COLOR "\033[0m"

int nb_jobs = 0;

int nb_chiffres(int n){
    if(n==0){ return 1;}
    int res = 0;
    while(n>0){
        n=n/10;
        ++res;
    }
    return res;
}

char* chemin_tronque(char* path, char* buffer){
    /* "[nb de jobs]path$ " + couleurs */

    // 4 = "[]$ " 
    int taille_max_chemin = 30-4-nb_chiffres(nb_jobs);
    char* new_path = malloc((taille_max_chemin+1)*(sizeof(char)));
    assert(new_path!=NULL);

    // Si le chemin dépasse la taille max, on le tronque
    if(strlen(path)>taille_max_chemin){
        int debut = strlen(path)-(taille_max_chemin-3);
        char* chem = malloc((taille_max_chemin+1)*(sizeof(char)));
        assert(chem!=NULL);
        strncpy(chem, path+debut, taille_max_chemin+3);
        sprintf(new_path, "...%s", chem);
        free(chem);
    }
    // Sinon, on le garde tel quel
    else{
        strcpy(new_path, path);
    }
    strcpy(buffer, new_path);
    free(new_path);
    return buffer;
}

int evaluate_cmd(const char * cmd){
    if(!strcmp(cmd, "pwd")){
        pwd();
    }
    if(!strcmp(cmd, "exit")){
        write(1, "exiting...\n", 12);
        exit(EXIT_SUCCESS);
    }
    return 0;
}

int main(){
    puts("~ Mon terminal ~");
    while(1){
        int last_back_value = 99;
        char* prompt_buffer = calloc(30+1, sizeof(char));
        char* chemin = calloc(25+1, sizeof(char));
        assert(prompt_buffer!=NULL);
        assert(chemin!=NULL);
        sprintf(prompt_buffer, "%s[%d]%s%s%s$ ", 
                PURPLE_TEXT, nb_jobs, CYAN_TEXT, 
                chemin_tronque(construit_chemin(),chemin), 
                RESET_COLOR);
        char* ligne = readline(prompt_buffer);
        evaluate_cmd(ligne);
        free(ligne);
        free(prompt_buffer);
        free(chemin);
    }
}