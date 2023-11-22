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

//Cette fonction renvoie le nom du répertoire dans lequel on se trouve
//Cette fonction renvoie le nom du répertoire dans lequel on se trouve
char *nom_du_repertoire(char * courant) {
    char *tmp = calloc((strlen(courant)+4),sizeof(char)); // +3 pour "/.."
    if (tmp== NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    sprintf(tmp,"%s/..",courant);
    //on ouvre le repertoire parent;
    DIR *dirp = opendir(tmp);
    struct dirent *entry;
    char* ref=calloc(PATH_MAX+1,sizeof(char));
    char* res=calloc(PATH_MAX,sizeof(char));
    assert(ref!=NULL);
    assert(res!=NULL);
    struct stat st;

    if (stat(courant, &st) == -1) {
        
        perror("stat");
        return NULL;
    }
    //on recupère l'inoeud du noeud courant (./)
    int inoeud = st.st_ino;

    /*On va parcourir tous les dossier du repertoire parents 
    puis dès qu'on va trouver un répertoir dont l'inoeud est 
    égale à la variable inoeud on renvoie le nom de ce répertoire
    */
    while ((entry = readdir(dirp))){
        sprintf(ref, "%s/%s", tmp, entry->d_name);
        if (stat(ref, &st) == -1) {
            perror("stat");
            free(tmp);
            free(ref);
            free(res);
            closedir(dirp);
            return NULL;
        }
      
        if (st.st_ino == inoeud) {
            sprintf(res, "/%s",entry->d_name);  
            free(tmp);
            free(ref);
            closedir(dirp);
            return res;
        }
        
    }
    free(tmp);
    free(ref);
    free(res);
    closedir(dirp);
    return NULL;
}
/*on verifie si courant est la racine c'est à dire 
si son inoeud est egale à celui de son père
*/
int estRacine(const char* courant){     
    char* res =calloc(PATH_MAX+1,sizeof(char));
    DIR *dirp = opendir(courant);
    struct dirent *entry;
    struct stat st;
    if (stat(courant, &st) == -1) {
        closedir(dirp);
        free(res);
      perror("stat");
      return 0;
    }
    int inoeud = st.st_ino;
    while((entry = readdir(dirp))){
         sprintf(res, "%s/%s", courant, entry->d_name);
        if (!strcmp(entry->d_name,"..")) {
             if(stat(res,&st)==-1){
                closedir(dirp);
                free(res);
                perror("stat");
                return 0;
            }
            if(st.st_ino == inoeud){
                free(res);
                closedir(dirp);
                return 1;
            }
            break;
        }
    }
    free(res);
    closedir(dirp);
    return 0;
 
}
//On construit le chemin de manière recursive en remontant vers la racine
int  construit_chemin_aux(char * courant, char * pwd) {
    if(estRacine(courant)){
        return 1;
    }
    else{
        char *repertoire = nom_du_repertoire(courant);
        if (repertoire == NULL) {
            return 0;
        }
        char * new_courant=calloc(PATH_MAX+1,sizeof(char));
        assert(new_courant!=NULL);
        
        strcpy(new_courant,courant);
        sprintf(courant, "%s%s", new_courant, "/..");
        free(new_courant);
        char * new_pwd=calloc(PATH_MAX+1,sizeof(char));
        assert(new_pwd!=NULL);
        strcpy(new_pwd,pwd);
        sprintf(pwd, "%s%s", repertoire, new_pwd);    
        free(repertoire);
        free(new_pwd);
        return construit_chemin_aux(courant, pwd);
    }
}
//cette fonction retournera la référence absolue du répertoire courant ./
char*  construit_chemin() {
    
    // courant est un chemin du style "./../.."
    char *courant = calloc (PATH_MAX+1,sizeof(char));
    assert(courant!=NULL);
    sprintf(courant,"."); 
    char *  pwd = calloc (PATH_MAX+1,sizeof(char));
    assert(pwd!=NULL);
    construit_chemin_aux(courant, pwd);
    free(courant);
    // Libérer pwd si construit_chemin_aux a retourné NULL
    if (pwd == NULL) {
        return NULL;
    }
    return pwd;
}
//affiche le chemin absolu du répertoire courant
int pwd(const char* currPath){
  char * pwd;
  pwd = construit_chemin();
  printf("%s\n", pwd);
  free(pwd);
  return 0;  

}
//int mon_exit(int val){
//    return exit(val);
//}