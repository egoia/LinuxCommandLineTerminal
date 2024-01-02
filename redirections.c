#include "redirections.h"

void print_errors(char * fic){
    switch(errno){
        case EACCES : 
            perror("ERREUR : Permissions insuffisantes.");
            break;
        case EEXIST :
            perror("ERREUR : Le fichier existe déjà.");
            fprintf(stderr, "%s", fic);
            break;
        case EISDIR :
            perror("ERREUR : C'est un répertoire.");
            break;
        case ENOENT :
            perror("ERREUR : Le fichier n'existe pas.");
            break;
        default : 
            perror("ERREUR : Ouverture du fichier impossible.");
            break;
    }
}

int redirect(char* fic, char* type){
    if(is_redirect(type)){
        if(!strcmp(type,"<")){
            int fd = open(fic, O_RDONLY);
            if(fd==-1){
                print_errors(fic);
                return 1;
            }   
            if(dup2(fd,STDIN_FILENO)==-1){
                close(fd);
                perror("ERREUR : dup2 (redirect)");
                return 1;
            }
            close(fd);
        }
        else if(!strcmp(type,">")){
            int fd = open(fic, O_WRONLY|O_CREAT|O_EXCL, 0666);
            if(fd==-1){
                print_errors(fic);
                return 1;
            }   
            if(dup2(fd,STDOUT_FILENO)==-1){
                close(fd);
                perror("ERREUR : dup2 (redirect)");
                return 1;
            }
            close(fd);
        }
        else if(!strcmp(type,">|")){
            int fd = open(fic, O_WRONLY|O_TRUNC|O_CREAT, 0666);
            if(fd==-1){
                print_errors(fic);
                return 1;
            }   
            if(dup2(fd,STDOUT_FILENO)==-1){
                close(fd);
                perror("ERREUR : dup2 (redirect)");
                return 1;
            }
            close(fd);
        }
        else if(!strcmp(type,">>")){
            int fd = open(fic, O_WRONLY|O_APPEND|O_CREAT, 0666);
            if(fd==-1){
                print_errors(fic);
                return 1;
            } 
            if(dup2(fd,STDOUT_FILENO)==-1){
                close(fd);
                perror("ERREUR : dup2 (redirect)");
                return 1;
            }
            close(fd);
        }
        else if(!strcmp(type,"2>")){
            int fd = open(fic, O_WRONLY|O_CREAT|O_EXCL, 0666);
            if(fd==-1){
                print_errors(fic);
                return 1;
            }   
            if(dup2(fd,2)==-1){
                close(fd);
                perror("ERREUR : dup2 (redirect)");
                return 1;
            }
            close(fd);
        }
        else if(!strcmp(type,"2>|")){
            int fd = open(fic, O_WRONLY|O_TRUNC|O_CREAT, 0666);
            if(fd==-1){
                print_errors(fic);
                return 1;
            }   
            if(dup2(fd,2)==-1){
                close(fd);
                perror("ERREUR : dup2 (redirect)");
                return 1;
            }
            close(fd);
        }
        else if(!strcmp(type,"2>>")){
            int fd = open(fic, O_WRONLY|O_APPEND|O_CREAT, 0666);
            if(fd==-1){
                print_errors(fic);
                return 1;
            }
            if(dup2(fd,2)==-1){
                close(fd);
                perror("ERREUR : dup2 (redirect)");
                return 1;
            }
            close(fd);
        }
    }
    else{
        perror("La redirection n'est pas reconnue");
        return 1;
    }
    return 0;
}

/*int redirect(const char* fic, int nbCommandes, char* commandes[][3], const char* type){
    int pipes[nbCommandes - 1][2];

    // Créer les pipes
    for (int i = 0; i < nbCommandes - 1; i++) {
        if (pipe(pipes[i]) == -1) {
            perror("Erreur lors de la création des tubes");
            exit(EXIT_FAILURE);
        }
    }

    // Iterer sur les commandes
    for (int i = 0; i < nbCommandes; i++) {
        pid_t fils = fork();

        if (fils == -1) {
            perror("Erreur lors de la création du processus fils");
            exit(EXIT_FAILURE);
        }

        if (fils == 0) {
            // Code du processus fils

            // Fermer les extrémités inutilisées des tubes
            if (i < nbCommandes- 1) {
                close(pipes[i][0]); 
                close(pipes[i][1]); 
            }

            // Rediriger l'entrée standard depuis le tube précédent
            if (i > 0) {
                dup2(pipes[i - 1][0], STDIN_FILENO);
                close(pipes[i - 1][0]);
            }
            if(!strcmp(type,"<")){
                int fd = open(fic, O_RDONLY);
                if(fd==-1){
                    print_errors();
                    return 1;
                }   
                if(dup2(fd,STDIN_FILENO)==-1){
                    close(fd);
                }
                close(fd);
            }
            else if(!strcmp(type,">")){
                int fd = open(fic, O_WRONLY|O_CREAT|O_EXCL, 0600);
                if(fd==-1){
                    print_errors();
                    return 1;
                }   
                if(dup2(fd,STDOUT_FILENO)==-1){
                    close(fd);
                }
                close(fd);
            }
            else if(!strcmp(type,">|")){
                int fd = open(fic, O_WRONLY|O_TRUNC|O_CREAT, 0600);
                if(fd==-1){
                    print_errors();
                    return 1;
                }   
                if(dup2(fd,STDOUT_FILENO)==-1){
                    close(fd);
                }
                close(fd);
            }
            else if(!strcmp(type,">>")){
                int fd = open(fic, O_WRONLY|O_APPEND|O_CREAT, 0600);
                if(fd==-1){
                    print_errors();
                    return 1;
                }   
                if(dup2(fd,STDOUT_FILENO)==-1){
                    close(fd);
                }
                close(fd);
            }
            else if(!strcmp(type,"2>")){
                int fd = open(fic, O_WRONLY|O_CREAT|O_EXCL, 0600);
                if(fd==-1){
                    print_errors();
                    return 1;
                }   
                if(dup2(fd,2)==-1){
                    close(fd);
                }
                close(fd);
            }
            else if(!strcmp(type,"2>|")){
                int fd = open(fic, O_WRONLY|O_TRUNC|O_CREAT, 0600);
                if(fd==-1){
                    print_errors();
                    return 1;
                }   
                if(dup2(fd,2)==-1){
                    close(fd);
                }
                close(fd);
            }
            else if(!strcmp(type,"2>>")){
                int fd = open(fic, O_WRONLY|O_APPEND|O_CREAT, 0600);
                if(fd==-1){
                    print_errors();
                    return 1;
                }   
                if(dup2(fd,2)==-1){
                    close(fd);
                }
                close(fd);
            }
            if (i < nbCommandes-1) {
                dup2(pipes[i][1], STDOUT_FILENO);
                close(pipes[i][1]);
            }
    }
    if(!){

    }
    else{
        if(i>0){
            close(pipes[i-1][0]);
        }
        if(i<nbCommandes-1){
            close(pipes[i][1]);
        }
        wait(NULL);
    }
    }
    for(int i = 0; i<nbCommandes; ++i){
        close(pipes[i][0]);
        close(pipes[i][1]);
    } 
    return 0;
}
*/