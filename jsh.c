#include "jsh.h"
#include "commandes.h"
#include "redirections.h"
#define RED_TEXT "\033[1;31m"
#define GREEN_TEXT "\033[1;32m"
#define BLUE_TEXT "\033[34m"
#define PURPLE_TEXT "\033[0;35m"
#define CYAN_TEXT "\033[36m"
#define RESET_COLOR "\033[0m"

int nb_jobs = 0;
int last_return_value=0; // la dernière valeur retournée

struct Job* jobsList;
unsigned int jobsListSize = 0;

// pour la taille du prompt 
// en fonction du nbr de jobs
int nb_chiffres(int n){
    if(n==0){ return 1;}
    int res = 0;
    while(n>0){
        n=n/10;
        ++res;
    }
    return res;
}

// fonction pour tronquer le chemin 
// en fonction de la taille du reste
// des éléments du prompt 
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

//compte le nombre de mots d'une chaine de characteres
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

bool is_redirect(char* r){
    return (strstr(" < > >| >> 2> 2>| 2>> ",r)!=NULL
            && (strcmp(r,"2")!=0) && (strcmp(r,"|")!=0));
}

void procesusDone(struct Job* jobs, unsigned jobsSize) {
    for (int i = 0; i < jobsSize; ++i) {
        if (jobs[i].status == 1) { // Job en cours d'exécution
            int status;
            pid_t wpid = waitpid(jobs[i].pid, &status, WNOHANG);
            if (wpid == -1) {
                perror("waitpid");
            } else if (wpid != 0) { // Le processus fils a changé d'état
                if (WIFEXITED(status)) {
                    last_return_value = WEXITSTATUS(status);
                } else if (WIFSIGNALED(status)) {
                    last_return_value = WTERMSIG(status);
                }
                majStatusJobs(jobs[i].pid, jobs, 0, jobsSize); // Mettre à jour le statut du job
            }
        }
    }
}

void sigchld_handler(int signum) {
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
         majStatusJobs(pid, jobsList, 0, jobsListSize); 
    }
}

int evaluate_ligne(char* ligne, char* previous_path, char* prompt_buffer,struct Job* jobs,unsigned int* jobsSize){
    char* copy_line = malloc(sizeof(char)*(strlen(ligne)+1));
    strcpy(copy_line,ligne);
    char* rest;

    bool arriere_plan = false;
    int longueur_ligne = strlen(copy_line);
    if (longueur_ligne > 0 && copy_line[longueur_ligne - 1] == '&') {
        arriere_plan = true;
        copy_line[longueur_ligne-1] = '\0';
    }

    char* mot = strtok_r(copy_line,"\t ", &rest);

    if(mot!=NULL){
        char* cmd = malloc(sizeof(char)*(strlen(ligne)+1));
        strcpy(cmd,mot);
        mot = strtok_r(NULL,"\t ", &rest);
        while(mot!=NULL && !is_redirect(mot)){
            strcat(cmd, " ");
            strcat(cmd, mot);
            mot = strtok_r(NULL,"\t ", &rest);
        }

        while(mot!=NULL){
            char* type = strdup(mot);
            mot = strtok_r(NULL,"\t ", &rest);
            if(mot==NULL){
                return 1;
            }
            char* fic = strdup(mot);
            if((last_return_value=redirect(fic, type))==1){
                free(copy_line);
                free(cmd);
                free(fic);
                free(type);
                return 1;
            }
            free(fic);
            free(type);
            mot = strtok_r(NULL, "\t ", &rest);
        }

        int nbr_mots = nombreMots(cmd);
        if(nbr_mots>0){
            if(arriere_plan){
                int status;
                pid_t pid=fork();
                switch(pid){
                    case -1 :
                        perror("fork dans copy_line");
                        free(copy_line);
                        free(cmd);
                        return 1;
                    case 0 :
                        setpgid(0,0);
                        evaluate_cmd(cmd, nbr_mots, previous_path, prompt_buffer,jobs,*jobsSize,true,getpid());
                        free(copy_line);
                        free(prompt_buffer);
                        free(ligne);
                        free(cmd);
                        exit(0);
                    default :   
                    //setpgid(pid,pid);
                        struct Job newJob=createJob(pid,cmd,1);
                        jobs[(*jobsSize)]=newJob;
                        ++(*jobsSize);
                        ++nb_jobs;
                        //fprintf(stderr, "[%d] %d Running    %s\n",jobs[*(jobsSize)-1].jobsId,newJob.pid,jobs[*(jobsSize)-1].commande);
                        printJob(newJob, 2);
                        free(copy_line);
                        free(cmd);
                        return 0;
                }
                if (WIFEXITED(status)) {
                    last_return_value = WEXITSTATUS(status);
                }
            }

            evaluate_cmd(cmd, nbr_mots, previous_path, prompt_buffer,jobs,*jobsSize,false,0);

            free(copy_line);
            free(cmd);
            return 0;
        }

        free(copy_line);
        free(cmd);
        return 1;
    }
    free(copy_line);
    return 1;
}

void evaluate_cmd(char * cmd, int nbr_mots, char* previous_path, char* prompt_buffer,struct Job* jobs,unsigned int nbJobs,bool background,pid_t pid){
    char* copy_cmd = malloc(sizeof(char)*(strlen(cmd)+1));
    strcpy(copy_cmd,cmd);
    char* rest;
    //on découpe la ligne en mots
    char* mot = strtok_r(copy_cmd,"\t ", &rest);

    //on cherche quelle commande est appelée
    if(mot!=NULL){
        if(strcmp(mot,"cd")==0){//commande cd
            if(nbr_mots == 2){
                //on enregistre le chemin avant de se deplacer pour cd -
                char* cwd = malloc(PATH_MAX);
                getcwd(cwd, PATH_MAX);

                mot = strtok_r(NULL,"\t ", &rest);
                if(!strcmp(mot, "-")){//cas cd -
                    last_return_value=mon_cd(previous_path);
                }
                else{//cas cd chemin
                    last_return_value=mon_cd(mot);
                }

                strcpy(previous_path,cwd);
                free(cwd);
            }
            else if(nbr_mots==1){//cas cd
                char* cwd = malloc(PATH_MAX);
                getcwd(cwd, PATH_MAX);

                last_return_value=mon_cd("~");

                strcpy(previous_path,cwd);
                free(cwd);
            }
            else{//erreur de cd
                last_return_value=1;
                write(2,"Il y a trop d'arguments pour la commande cd.\n",45);
            }

        }

        else if(strcmp(mot,"pwd")==0){//commande pwd
            last_return_value=pwd();
        }

        else if(strcmp(mot,"exit")==0){//commande exit
            if(nbr_mots==2){//cas exit val
                if(jobsEnd(jobs,nbJobs)){
                    last_return_value=0;
                    mot = strtok_r(NULL,"\t ", &rest);
                    int val =atoi(mot);
                    mon_exit(val);
                }
                else last_return_value=1;
            }
            else {//cas exit
                free(copy_cmd);
                free(cmd);
                free(previous_path);
                free(prompt_buffer);
                mon_exit(last_return_value);
            }
            
        }
        else if(strcmp(mot,"?")==0){
            //on affiche la dernière valeur de retour, mise à jour à chaque commande
            fprintf(stdout, "%d\n", last_return_value); 
            last_return_value = 0;
        }
        else if(strcmp(mot,"jobs")==0){
            procesusDone(jobs,nbJobs);
            printJobs(jobs,&nbJobs,&nb_jobs);
            last_return_value = 0;
        }

        else if(strcmp(mot,"kill")==0){
            int sig = 15;
            int pid = -1;
            if(nbr_mots==1){
                fprintf(stderr, "kill : usage : kill [-signal] [pid]\n");
                last_return_value = 1;
            }
            else if (nbr_mots==2){
                mot = strtok_r(NULL, "\t ", &rest);
                if(mot[0]=='%'){
                    int num_job = atoi(mot+1);
                    for(int i=0;i<nbJobs;++i){
                        if(jobs[i].jobsId==num_job){
                            pid = jobs[i].pid;
                            last_return_value = mon_kill(sig, pid, jobs, nbJobs,&nb_jobs);
                        }
                    }
                }
                else if(isdigit(mot[0])){
                    pid = atoi(mot);
                    last_return_value = mon_kill(sig, pid, jobs, nbJobs,&nb_jobs);
                }
                else{
                    fprintf(stderr, "kill : usage : kill [-signal] [pid]\n");
                    last_return_value = 1;
                }
            }
            else if(nbr_mots==3){
                mot = strtok_r(NULL, "\t ", &rest);
                if(mot[0]!='-'){
                    fprintf(stderr, "kill : usage : kill [-signal] [pid]\n");
                    last_return_value = 1; 
                }
                else{
                    sig = -(atoi(mot));
                    mot = strtok_r(NULL, "\t ", &rest);
                    if(mot[0]=='%'){
                        int num_job = atoi(mot+1);
                        for(int i=0;i<nbJobs;++i){
                            if(jobs[i].jobsId==num_job){
                                pid = jobs[i].pid;
                                last_return_value = mon_kill(sig, pid, jobs, nbJobs,&nb_jobs);
                            }
                        }
                    }
                    else if(isdigit(mot[0])){
                        pid = atoi(mot);
                        last_return_value = mon_kill(sig, pid, jobs, nbJobs,&nb_jobs);
                    }
                    else{
                        fprintf(stderr, "kill : usage : kill [-signal] [pid]\n");
                        last_return_value = 1;
                    }
                }
            }
        }

        else{//commande externe
            //on alloue le tableau d'arguments et on le remplit
            char** argv = malloc((nbr_mots+1)*sizeof(char*));
            argv[0] =strdup(mot);
            for(int i = 1; i<nbr_mots;++i){
                char* arg = strtok_r(NULL," \t", &rest);
                *(argv+i) = strdup(arg);
            }
            *(argv+nbr_mots)=NULL;
            if(background){
                if(execvp(mot, argv)==-1){//si l'execution ne marche pas on écrit le message d'erreur qui convient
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
                            free(copy_cmd);
                            exit(last_return_value);
                        }
            }
            else{
            pid_t fils;
            //on crée le processus fils qui executera la commande
            switch(fils=fork()){
                case -1 : //le fork n'a pas marché
                    perror("fork");
                    last_return_value=1;
                    break;
                case 0 ://le code du fils
                    
                    if(execvp(mot, argv)==-1){//si l'execution ne marche pas on écrit le message d'erreur qui convient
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
                            free(copy_cmd);
                            exit(last_return_value);
                        }
                        
                default ://le code du père
                    int status;
                    struct Job newJob=createJob(fils,cmd,1);
                    jobsList[jobsListSize]=newJob;
                    ++jobsListSize;
                    ++nb_jobs;
                    waitpid(fils, &status,WUNTRACED | WCONTINUED);
                    if(WIFEXITED(status)){//on récupère la valeur de retour du processus fils
                        last_return_value = WEXITSTATUS(status);
                        majStatusJobs(fils,jobsList,-1,jobsListSize);
                        --nb_jobs;
                    }

                    else if(WIFSTOPPED(status)){
                        int sig = WSTOPSIG(status);
                        printf("signal = %d\n",sig);
                        majStatusJobs(fils,jobsList,maj_statut_sig(sig,newJob.status),jobsListSize);
                        printJob(newJob, 2);
                        printf("condition stop \n");
                    }

                    else if(WIFCONTINUED(status)){
                        int sig = SIGCONT;
                        printf("signal = %d\n",sig);
                        majStatusJobs(fils,jobsList,maj_statut_sig(sig,newJob.status),jobsListSize);
                        printJob(newJob, 2);
                        printf("condition continue \n");
                    }
                    else if(WIFSIGNALED(status)){
                        int sig = WTERMSIG(status);
                        printf("signal = %d\n",sig);
                        majStatusJobs(fils,jobsList,maj_statut_sig(sig,newJob.status),jobsListSize);
                        printJob(newJob, 2);
                        printf("condition lautre \n");
                        /*char* mot = malloc(sizeof(char)*11);
                        switch(sig){
                            case SIGCONT :      
                                strcpy(mot,"Running   ");
                                break;
                            case SIGSTOP :
                            case SIGTSTP :
                                strcpy(mot,"Stopped   ");
                                break;
                            case SIGKILL :
                            case SIGTERM :
                                strcpy(mot,"Killed    ");
                                //newJob.status=-1;
                                break;
                            case SIGINT :
                            case SIGQUIT : 
                                strcpy(mot,"Interrupt ");
                                break;
                        }
                        fprintf(stderr,"[%d] %d %s %s\n", newJob.jobsId, newJob.pid, mot, newJob.commande);*/
                    }
                    break;
                }
            }
            
            //on libère la mémoire allouée pour le tableau
            for(int i = 0; i<nbr_mots;++i){
                free(*(argv+i));
            }
            free(argv);
        }
        while(mot!=NULL){//sert a s'assurer que strtok finit a NULL pour éviter les problèmes de thread
            mot = strtok_r(NULL," \t", &rest);
        }
    }
    free(copy_cmd);
}

char* prompt(){
    char* prompt_buffer = calloc(57,sizeof(char));
    // le chemin du répértoire courant
    char* chemin = calloc(PATH_MAX+1,sizeof(char));
    getcwd(chemin,PATH_MAX);
    char* cheminTronque = chemin_tronque(chemin);
    // on met le chemin (tronqué) dans le prompt 
    // (ainsi que le nb de jobs et les couleurs)
    int taille = strlen(cheminTronque) + nb_chiffres(nb_jobs) + 19 + 4 +6;
    snprintf(prompt_buffer, taille,
            "\001%s\002[%d]\001%s\002%s\001%s\002$ ", 
            PURPLE_TEXT, nb_jobs, CYAN_TEXT, 
            cheminTronque, RESET_COLOR);
    free(chemin);
    free(cheminTronque);
    return prompt_buffer;
}

int main(){
    // pour le readline
    rl_outstream = stderr;
    write(1,"~ Mon terminal ~\n",17);
    //on créé la list de jobs 
    jobsList=calloc(MAX_JOBS,sizeof(struct Job));
    //    unsigned int jobsListSize = 0;//le nombre de jobs dans la list (done/en cours)
    // On initialise previous_path pour cd -
    char* previous_path = malloc(PATH_MAX);
    getcwd(previous_path, PATH_MAX);
    struct sigaction sa;
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }
    // on ouvre notreterminal
    while(1){
        procesusDone(jobsList,jobsListSize);   
        //on affiche les jobs done avant d'afficher le prompts on met egalement à jour le nombre de jobs en cours
        printJobsDone(jobsList,&jobsListSize,&nb_jobs);
        char* prompt_buffer = prompt();
        
        // on laisse la main à l'utilisateur
        char* ligne = readline(prompt_buffer);
        add_history(ligne); // pour utiliser les flèches
          
        // CTRL+D
        if(!ligne){
            mon_exit(last_return_value);
        }

        int original_stdout = dup(1);
        int original_stdin = dup(0);
        int original_stderr = dup(2);
        // on récupère la ligne tapée par l'utilisateur et on l'évalue
        evaluate_ligne(ligne, previous_path, prompt_buffer,jobsList,&jobsListSize);
       
        dup2(original_stdin, 0);
        dup2(original_stdout, 1);
        dup2(original_stderr, 2);

        // on libère la mémoire allouée
        free(ligne);
        free(prompt_buffer);
    }
    free(previous_path);
    return 0;
}

/* idee de lelyas et du romano
  qd on fait un processus pour unnnn une commmande externe ou une commande en arriere plan 
  avant le exec on met un handler qui maj le job correspondant a chaque fois qu'il recot
  un signal et quil le print */