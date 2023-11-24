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

int nombreMots(char* s){
    int size = (strlen(s)+1);
    char* copy = malloc(size*sizeof(char));
    memmove(copy,s,size);
    char *rest;
    char* mot = strtok_r(copy, " \n", &rest);
    int nbr = 0;
    while(mot!=NULL){
        ++nbr;
        mot = strtok_r(NULL," \n", &rest);
    }
    free(copy);
    return nbr;
}

void evaluate_cmd(const char * ligne, int nbr_mots, char* previous_path){
    char* copy_line = malloc(sizeof(char)*(strlen(ligne)+1));
    strcpy(copy_line,ligne);
    char* rest;
    char* mot = strtok_r(copy_line,"\t ", &rest);
    if(mot!=NULL){
        if(strcmp(mot,"cd")==0){
            if(nbr_mots == 2){
                free(previous_path);
                char* cwd = malloc(PATH_MAX);;
                getcwd(cwd, PATH_MAX);

                mot = strtok_r(NULL,"\t ", &rest);
                mon_cd(mot);

                previous_path = cwd;
            }
            else if(nbr_mots==1){
                free(previous_path);
                char* cwd = malloc(PATH_MAX);;
                getcwd(cwd, PATH_MAX);

                mon_cd("");

                previous_path = cwd;
            }
            else{
                write(1,"il y a trop d'argument pour la commande cd\n",44);
            }

        }

        else if(strcmp(mot,"pwd")==0){
            puts("pwd");
            pwd();
        }

        else if(strcmp(mot,"exit")==0){
            puts("exit");
            write(1,"exiting...\n", 12);
            exit(EXIT_SUCCESS);
        }


        while(mot!=NULL){//sert a s'assurer que strtok finit a NULL pour éviter les problèmes de thread
            mot = strtok_r(NULL," \t", &rest);
        }
    }
    free(copy_line);
}



int main(){
    puts("~ Mon terminal ~");
    char* previous_path = malloc(PATH_MAX);
    getcwd(previous_path, PATH_MAX);
    while(1){
        // la dernière valeur retournée
        int last_back_value = 99;
        // le prompt
        char* prompt_buffer = calloc(53,sizeof(char));
        // le chemin du répértoire courant
        char* chemin = malloc(PATH_MAX);
        getcwd(chemin,PATH_MAX);
        // on tronque le chemin si nécessaire
        chemin_tronque(chemin);
        // on affiche notre prompt
        sprintf(prompt_buffer,
                "\001%s\002[%d]\001%s\002%s\001%s\002$ ", 
                PURPLE_TEXT, nb_jobs, CYAN_TEXT, 
                chemin, RESET_COLOR);
        printf("%s %d \n",prompt_buffer,strlen(prompt_buffer));
        // on laisse la main à l'utilisateur
        char* ligne = readline(prompt_buffer);
        // on récupère la ligne tapée par l'utilisateur et on l'évalue
        int nbr_mots = nombreMots(ligne);
        if(nbr_mots>0){
            evaluate_cmd(ligne, nbr_mots, previous_path);
        }
        // on libère la mémoire allouée
        free(chemin);
        free(ligne);
        free(prompt_buffer);
    }
    return 0;
}