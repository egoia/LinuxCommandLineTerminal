#include "commandes.h"
#include <readline/readline.h>
#include <readline/history.h>

#define RED_TEXT "\033[1;31m"
#define GREEN_TEXT "\033[1;32m"
#define BLUE_TEXT "\033[34m"
#define PURPLE_TEXT "\033[0;35m"
#define CYAN_TEXT "\033[36m"
#define RESET_COLOR "\033[0m"

int nb_jobs = 0;
int last_return_value=0;// la dernière valeur retournée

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
    /* "[nb de jobs]path$ " + couleurs */
    // 4 = "[]$ " 
    int taille_max_chemin = 30-4-nb_chiffres(nb_jobs);
    char* new_path = calloc(taille_max_chemin+1,sizeof(char));

    // Si le chemin dépasse la taille max, on le tronque
    if(strlen(path)>taille_max_chemin){
        int debut = strlen(path)-(taille_max_chemin-3);
        char* chem = malloc((taille_max_chemin-3)*(sizeof(char)+1));
        strncpy(chem, path+debut, taille_max_chemin+3);
        strcat(new_path, "...");
        strcat(new_path, chem);
        free(chem);
    }
    // Sinon, on le garde tel quel
    else{
        strcpy(new_path, path);
    }
    return new_path;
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

void evaluate_cmd(char * ligne, int nbr_mots, char* previous_path, char* prompt_buffer){
    char* copy_line = malloc(sizeof(char)*(strlen(ligne)+1));
    strcpy(copy_line,ligne);
    char* rest;
    char* mot = strtok_r(copy_line,"\t ", &rest);
    if(mot!=NULL){
        if(strcmp(mot,"cd")==0){
            if(nbr_mots == 2){
                char* cwd = malloc(PATH_MAX);;
                getcwd(cwd, PATH_MAX);

                mot = strtok_r(NULL,"\t ", &rest);
                if(!strcmp(mot, "-")){
                    last_return_value=mon_cd(previous_path);
                }
                else{
                    last_return_value=mon_cd(mot);
                }

                strcpy(previous_path,cwd);
                free(cwd);
            }
            else if(nbr_mots==1){
                char* cwd = malloc(PATH_MAX);;
                getcwd(cwd, PATH_MAX);

                last_return_value=mon_cd("~");

                strcpy(previous_path,cwd);
                free(cwd);
            }
            else{
                last_return_value=1;
                write(1,"Il y a trop d'arguments pour la commande cd.\n",45);
            }

        }

        else if(strcmp(mot,"pwd")==0){
            last_return_value=pwd();
        }

        /*else if(nbr_mots==1 && strncmp(mot,"./",2)==0){
            int val = system(mot);
            if(WIFEXITED(val)){
                last_return_value = WEXITSTATUS(val);
            }
            else{
                last_return_value = 1;
                perror("L'exécution du programme a échoué.\n");
            }
        }*/

        else if(strcmp(mot,"exit")==0){
            if(nbr_mots==2){
                last_return_value=0;
                mot = strtok_r(NULL,"\t ", &rest);
                int val =atoi(mot);
                mon_exit(val);
            }
            else {
                free(copy_line);
                free(ligne);
                free(previous_path);
                free(prompt_buffer);
                mon_exit(last_return_value);
            }
            
        }
        else if(strcmp(mot,"?")==0){
            fprintf(stdout, "%d\n", last_return_value); 
            last_return_value = 0;
        }

        else{
            char** argv = malloc((nbr_mots+1)*sizeof(char*));
            argv[0] =strdup(mot);
            for(int i = 1; i<nbr_mots;++i){
                char* arg = strtok_r(NULL," \t", &rest);
                *(argv+i) = strdup(arg);
            }
            *(argv+nbr_mots)=NULL;

            pid_t fils;
            switch(fils=fork()){
                case -1 : 
                    perror("fork\n");
                    last_return_value=1;
                    break;
                case 0 :
                    if(execvp(mot, argv)==-1){
                        last_return_value=1;
                        if(errno == ENOENT){
                            write(2, mot, strlen(mot));
                            write(2, " : Commande inconnue.\n", 22);
                        }
                        else if(errno == EINVAL){
                            perror("Arguments invalides\n");
                        }
                        else{
                            perror("Erreur d'exécution de la commande externe\n");
                        }
                        for(int i = 0; i<nbr_mots;++i){
                            free(*(argv+i));
                        }
                        free(argv);
                        free(copy_line);
                        exit(last_return_value);
                    }
                default :
                    int status;
                    wait(&status);
                    if(WIFEXITED(status)){
                        last_return_value = WEXITSTATUS(status);
                    }
                    break;
            }
            for(int i = 0; i<nbr_mots;++i){
                free(*(argv+i));
            }
            free(argv);
        }
        while(mot!=NULL){//sert a s'assurer que strtok finit a NULL pour éviter les problèmes de thread
            mot = strtok_r(NULL," \t", &rest);
        }
    }
    free(copy_line);
}

char* prompt(){
    char* prompt_buffer = calloc(57,sizeof(char));
    // le chemin du répértoire courant
    char* chemin = calloc(PATH_MAX+1,sizeof(char));
    getcwd(chemin,PATH_MAX);
    char* cheminTronque = chemin_tronque(chemin);
    // on met le chemin dans le prompt 
    // (ainsi que le nb de jobs et le $)
    snprintf(prompt_buffer, 56,
            "%s[%d]%s%s%s$ ", 
            PURPLE_TEXT, nb_jobs, CYAN_TEXT, 
            cheminTronque, RESET_COLOR);
    free(chemin);
    free(cheminTronque);
    return prompt_buffer;
}

int main(){
    rl_outstream = stderr;
    write(1,"~ Mon terminal ~\n",17);
    // On initialise previous_path pour cd -
    char* previous_path = malloc(PATH_MAX);
    getcwd(previous_path, PATH_MAX);
    while(1){
        char* prompt_buffer = prompt();
        // on laisse la main à l'utilisateur
        
        char* ligne = readline(prompt_buffer);
        add_history(ligne);
        // CTRL+D
        if(!ligne){
            mon_exit(last_return_value);
        }
        // on récupère la ligne tapée par l'utilisateur et on l'évalue
        int nbr_mots = nombreMots(ligne);
        if(nbr_mots>0){
            evaluate_cmd(ligne, nbr_mots, previous_path, prompt_buffer);
        }
        // on libère la mémoire allouée
        free(ligne);
        free(prompt_buffer);
    }
    free(previous_path);
    return 0;
}
