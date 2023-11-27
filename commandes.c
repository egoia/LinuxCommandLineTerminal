#include "commandes.h"

int mon_cd(const char* path){
    if(chdir(path)==-1){
        if(errno == ENOENT){
            printf("%s : Il n'existe pas de tel fichier ou dossier.\n", path);
        }
        else if(errno == ENOTDIR){
            printf("%s : N'est pas un dossier.\n", path);
        }
        else if(errno == EACCES){
            printf("%s : Vous n'avez pas les permissions nécessaires.\n", path);
        }
        else if(errno == EBADF){
            printf("%s : N'est pas un descripteur de fichiers valide.\n", path);
        }
        else{
            printf("%s : Une erreur est survenue lors de l'opération.\n", path);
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
    //write(1,"fermeture...\n", 13);
    exit(val);
}