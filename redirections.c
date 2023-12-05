#include "jsh.h"
#include "commandes.h"

void print_errors(){
    switch(errno){
        case EACCES : 
            perror("ERREUR : Permissions insuffisantes.\n");
            break;
        case EEXIST :
            perror("ERREUR : Le fichier existe déjà.\n");
            break;
        case EISDIR :
            perror("ERREUR : C'est un répertoire.\n");
            break;
        case ENOENT :
            perror("ERREUR : Le fichier n'existe pas.\n");
            break;
        default : 
            perror("ERREUR : Ouverture du fichier impossible.\n");
            break;
    }
}

int redirect(const char* fic, int nbCommandes, char* commandes[][3], const char* type){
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
                close(pipes[i][0]); // Extrémité de lecture du tube actuel
                close(pipes[i][1]); // Extrémité d'écriture du tube suivant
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
            if(/* executer la commande commandes[i][0] commandes[i] ici ==1*/0){
                return 1;
            }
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
    /*if(!strcmp(type,"|")){
        // pipes, *ELYAS*
    }*/
    }
    for(int i = 0; i<nbCommandes; ++i){
        close(pipes[i][0]);
        close(pipes[i][1]);
    }
    return 0;
}