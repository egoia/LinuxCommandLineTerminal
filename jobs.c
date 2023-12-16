#include "jobs.h"
static unsigned lastJobsId=0;

struct Job createJob(pid_t pid,char* cmd,int status){
    struct Job newJob;
    newJob.pid=pid;
    strcpy(newJob.commande, cmd);
    newJob.status=status;
    newJob.jobsId=++lastJobsId;
    return newJob;

}
//on verifie si tout les jobs sont finis 
int jobsEnd(const struct Job* jobs,int nbJobs){
    for(int i=0;i<nbJobs;i++){
        if(jobs[i].status!=-1)return 0;
          
    }
    return 1;
}
//pour mettre à jour le status d'un job;
void majStatusJobs(pid_t pid,struct Job* jobs,int status,int size){
    for(int i =0;i<size;++i){
        if(jobs[i].pid==pid){
            jobs[i].status=status;
        }
    }
    
}
//affiche les jobs terminé
int printJobsDone(struct Job * jobs,unsigned size,int* nbJobs,int original_stdout){
    for(int i = 0 ;i < size;++i){ 
        int taille = snprintf(NULL, 0, "[%d] %d Done       %s\n",jobs[i].jobsId, jobs[i].pid, jobs[i].commande);
        char* tmp = malloc(sizeof(char)*(taille+1));
        switch (jobs[i].status)
        {
        case -2:
            sprintf(tmp, "[%d] %d Killed     %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande);
            --(*nbJobs);  
            jobs[i].status=-1;
            if(jobs[i].jobsId==lastJobsId)--lastJobsId;
            write(original_stdout, tmp, taille);
            break;
        case 3 :
            sprintf(tmp, "[%d] %d Interrupt  %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande);
            --(*nbJobs);  
            jobs[i].status=-1;
            if(jobs[i].jobsId==lastJobsId)--lastJobsId;
            write(original_stdout, tmp, taille);
            break;
        case 4 :
            sprintf(tmp, "[%d] %d Terminated %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande);
            --(*nbJobs);  
            jobs[i].status=-1;
            if(jobs[i].jobsId==lastJobsId)--lastJobsId;
            write(original_stdout, tmp, taille);
            break;
        case 0 :
            sprintf(tmp, "[%d] %d Done       %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande);
            --(*nbJobs);  
            jobs[i].status=-1;
            if(jobs[i].jobsId==lastJobsId)--lastJobsId;
            write(original_stdout, tmp, taille);
            break;
        default : 
            break;
        }
        free(tmp);
    }
    return 1;
}

int printJob(struct Job * jobs ,int jobsSize,int* nbJobs, int original_stdout){ 
    for(int i=0;i<jobsSize;++i){
        int taille = snprintf(NULL, 0, "[%d] %d Done       %s\n",jobs[i].jobsId, jobs[i].pid, jobs[i].commande);
        char* tmp = malloc(sizeof(char)*(taille+1));;
        switch (jobs[i].status)
        {
            case -1:         
                break;
            case 0:
                sprintf(tmp, "[%d] %d Done       %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande);       
                jobs[i].status=-1;
                break;
            case 1:      
                sprintf(tmp, "[%d] %d Running    %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande);
                break;
            case 2:
                sprintf(tmp, "[%d] %d Stopped    %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande); 
               break;
            case -2 :
                sprintf(tmp, "[%d] %d Killed     %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande); 

                break;
            case 3 : 
                sprintf(tmp, "[%d] %d Interrupt  %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande); 
                break;
            case 4 : 
                sprintf(tmp, "[%d] %d Terminated %s\n", jobs[i].jobsId, jobs[i].pid, jobs[i].commande); 
                break;
            default:
                return 1 ;
            }
        write(original_stdout, tmp, taille);
        free(tmp);

        
    }      
    //si tout les jobs sont finis alors on free les commandes de tout les du tableau puis on reinitialise les pointeur 
    if(jobsEnd(jobs,jobsSize)){      
        lastJobsId=0;
        *nbJobs=0;
    }

    return 0;
}