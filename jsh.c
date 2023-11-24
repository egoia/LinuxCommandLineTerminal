#include "commandes.internes.h"
#include <readline/readline.h>
#include <readline/history.h>
#define RED_TEXT "\033[1;31m"
#define GREEN_TEXT "\033[1;32m"
#define RESET_COLOR "\033[0m"

char* previous_path;
int main(){
    int last_back_value = 99;
    char* prompt_buffer = malloc(30*sizeof(char));
    getcwd(previous_path, PATH_MAX);
    while(1){
       char* ligne = readline("prompt");
        int nbr_mots = nombreMots(ligne);
        if(nbr_mots>0){
            evaluate_cmd(ligne, nbr_mots);
        } 
    }


}

int evaluate_cmd(const char * ligne, int nbr_mots){
    char* rest;
    mot = strtok_r(ligne,"\t ", &rest);
    if(mot!=NULL){
        if(strcmp(mot,"cd")==0){
            if(nbr_mots == 2){
                free(previous_path)
                char* cwd;
                getcwd(cwd, PATH_MAX);

                mot = strtok_r(NULL,"\t ", &rest);
                cd(mot);

                previous_path = cwd;
            }
            else if(nbr_mots==1){
                free(previous_path);
                char* cwd; 
                getcwd(cwd, PATH_MAX);

                cd("");

                previous_path = cwd;
            }

        }

        else if(strcmp(mot,"pwd")==0){
            //pwd
        }

        else if(strcmp(mot,"exit")==0){
            //exit
        }



        while(mot!=NULL){//sert a s'assurer que strtok finit a NULL pour éviter les problèmes de thread
            mot = strtok_r(NULL," \t", &rest);
        }
    }


}

char* maj_prompt(char* path, char* buffer){
    /* "[nb de jobs]path$ " + couleurs */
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