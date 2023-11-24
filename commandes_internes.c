#include "commandes_internes.h"


int mon_cd2(const char* path){
    struct stat st;
    if(stat(path, &st)!=0){
        perror("");
        return -1;
    }
    if(!S_ISDIR(st.st_mode)){
        perror("");
        return -2;
    }
    if(chdir(path)!=0){
        return -3;
    }
    return 0;
}

int mon_cd(const char* path){
    if(chdir(path)==-1){
        if(errno == ENOENT){
            printf("\n%s : Il n'existe pas de tel fichier ou dossier.", path);
        }
        else if(errno == ENOTDIR){
            printf("\n%s : N'est pas un dossier.", path);
        }
        else if(errno == EACCES){
            printf("\n%s : Vous n'avez pas les permissions nécessaires.", path);
        }
        else if(errno == EBADF){
            printf("\n%s : N'est pas un descripteur de fichiers valide.", path);
        }
        else{
            printf("\n%s : Une erreur est survenue lors de l'opération.", path);
        }
        return 1;
    }
    return 0;
}


//affiche le chemin absolu du répertoire courant
int pwd(){
  char * pwd=calloc(PATH_MAX+1,sizeof(char));
  getcwd(pwd,PATH_MAX);
  printf("%s\n", pwd);
  free(pwd);
  return 0;  

}
//int mon_exit(int val){
//    return exit(val);
//}