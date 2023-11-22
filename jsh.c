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

int chemin_tronque(char* path){
    // "[nb de jobs]path$ " + couleurs 
    // 4 = "[]$ " 
    int taille_max_chemin = 30-4-nb_chiffres(nb_jobs);

    // Si le chemin dépasse la taille max, on le tronque
    if(strlen(path)>taille_max_chemin){
        int debut = strlen(path)-(taille_max_chemin-3);
        char* tmp = calloc(taille_max_chemin+1, sizeof(char));
        strcpy(tmp, path);
        sprintf(path, "...%s", tmp+debut);
        free(tmp);
    }
    // Sinon, on le garde tel quel
    return 0;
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
        // la dernière valeur retournée
        int last_back_value = 99;
        // le prompt
        char* prompt_buffer = calloc(30+1,sizeof(char));
        // le chemin du répértoire courant
        char* chemin = construit_chemin();
        // on tronque le chemin si nécessaire
        chemin_tronque(chemin);
        // on affiche notre prompt
        sprintf(prompt_buffer,
                "\001%s\002[%d]\001%s\002%s\001%s\002$ ", 
                PURPLE_TEXT, nb_jobs, CYAN_TEXT, 
                chemin, RESET_COLOR);
        // on laisse la main à l'utilisateur
        char* ligne = readline(prompt_buffer);
        // on récupère la ligne tapée par l'utilisateur et on l'évalue
        evaluate_cmd(ligne);
        // on libère la mémoire allouée
        free(chemin);
        free(ligne);
        free(prompt_buffer);
    }
    return 0;
}