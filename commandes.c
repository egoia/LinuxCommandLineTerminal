#include "commandes.h"

// se déplacer dans l'arborescence
int mon_cd(const char* path){
    // Cas "cd ~" : (cd sans argument)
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

    // Cas "cd chem" : (cd avec un argument)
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
  // récupérer le chemin
  if(getcwd(pwd,PATH_MAX+1)==NULL){
    free(pwd);
    return 1;
  }
  // écrire le chemin sur la sortie standard
  write(1,pwd,strlen(pwd));
  write(1,"\n",1);
  free(pwd);
  return 0;  

}

int kill_pid(int sig, pid_t pid){
    
    if(sig==0){
        sig = SIGTERM;
    }
    if(kill(pid, sig)==-1){
        switch(errno){
            case EINVAL :
                perror("ERREUR kill : Le signal donné n'existe pas");
                return 1;
            case EPERM : 
                perror("ERREUR kill : Opération non permise");
                return 1;
            case ESRCH :
                perror("Erreur kill : Le pid donné n'existe pas");
                return 1;
            default : 
                perror("kill : Une erreur s'est produite");
                return 1;
        }
    }
    return 0;
}

int mon_kill(int sig, int pid, struct Job* jobs, int nb_jobs,int* jobsCur){
      
    for(size_t i = 0; i<nb_jobs; ++i){
       
        if(jobs[i].pid==pid){
            int statut;
            switch(sig){
                case 0 : 
                    statut = -2;                 
                    break;
                case SIGKILL :
                    statut = -2;                    
                    break;
                case SIGTERM : 
                    statut = 4;                
                    break;
                case SIGSTOP :
                case SIGTSTP :
                    statut = 2;                  
                    break;
                case SIGCONT :
                    if(jobs[i].status==2){ statut = 1; ++(*jobsCur);}
                    else statut = jobs[i].status;
                    break;
                case SIGINT :
                case SIGQUIT :
                    statut = 3;
                    break;
                case SIGUSR1 :
                    statut = 5;
                default : 
                    statut = jobs[i].status;
                    break;
            }
            majStatusJobs(jobs[i].pid,jobs,statut,nb_jobs);
            jobs[i].gotSig=true;
            return kill_pid(sig, jobs[i].pid);
        }
    }
    return 1;
}

// quitter le programme
int mon_exit(int val){
    write(1,"fermeture...\n", 13);
    exit(val);
}