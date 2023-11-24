#include "commandes_internes.h"

int cd(const char* path){
    
}
//affiche le chemin absolu du répertoire courant
int pwd(){
  char * pwd=calloc(PATH_MAX+1,sizeof(char));
  getcwd(pwd,PATH_MAX);
  printf("%s\n", pwd);
  free(pwd);
  return 0;  

}
int exit(int val){
    return exit(val);
}