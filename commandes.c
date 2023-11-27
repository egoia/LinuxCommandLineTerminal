#include "commandes.h"

int mon_cd(const char* path){
    if(!strcmp(path,"~")){
        const char* home = getenv("HOME");
        if(home==NULL){
            fprintf(stderr, "Impossible de récupérer le répertoire personnel.\n");
            return 1;    
        }
        if(chdir(home)!=0){
            perror("Une erreur est survenue lors de l'opération.");
            return 1;
        }
        return 0;
    }
    if(chdir(path)==-1){
        if(errno == ENOENT){
            fprintf(stderr, "%s : Il n'existe pas de tel fichier ou dossier.\n", path);
        }
        else if(errno == ENOTDIR){
            fprintf(stderr, "%s : N'est pas un dossier.\n", path);
        }
        else if(errno == EACCES){
            fprintf(stderr, "%s : Vous n'avez pas les permissions nécessaires.\n", path);
        }
        else if(errno == EBADF){
            fprintf(stderr, "%s : N'est pas un descripteur de fichiers valide.\n", path);
        }
        else{
            fprintf(stderr, "%s : Une erreur est survenue lors de l'opération.\n", path);
        }
        return 1;
    }
    return 0;
}


//affiche le chemin absolu du répertoire courant
int pwd(){
  char * pwd=calloc(PATH_MAX+1,sizeof(char));
  if(getcwd(pwd,PATH_MAX+1)==NULL){
    free(pwd);
    return 1;
  }
  write(1,pwd,strlen(pwd));
  write(1,"\n",1);
  free(pwd);
  return 0;  

}

int mon_exit(int val){
    write(1,"fermeture...\n", 13);
    exit(val);
}