#include "jobs.h"
static unsigned lastJobsId=0;

struct Job createJob(pid_t pid,char* cmd,int status){
    struct Job newJob;
    newJob.pid=pid;
    strcpy(newJob.commande, cmd);
    newJob.status=status;
    newJob.jobsId=++lastJobsId;
    newJob.gotSig=false;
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
        if(jobs[i].pid==pid&&jobs[i].status!=-2&&jobs[i].status!=3&&jobs[i].status!=4){
            jobs[i].status=status;
        }
    }
}
//affiche les jobs terminé
int printJobsDone(struct Job * jobs,unsigned* size,int* nbJobs, bool cmd_jobs){
    for(int i = 0 ;i < *size;++i){ 
        char* mot = malloc(sizeof(char)*12);
        bool b = true;
       
        switch (jobs[i].status)
        {
        case -2:
        case 4 :
            strcpy(mot,"Killed    ");
            break;
        case 3 :
            strcpy(mot,"Interrupt ");
            break;
        /*case 4 :
            strcpy(mot,"Terminated");
            break;*/
        case 0 :
            strcpy(mot,"Done      ");
            break;
        default : 
            b = false;
            break;
        }
        if(!jobs[i].gotSig){
            if(b){
                --(*nbJobs);  
                jobs[i].status=-1;
                if(jobs[i].jobsId==lastJobsId)--lastJobsId;
                if(!cmd_jobs) fprintf(stderr, "[%d] %d %s %s\n", jobs[i].jobsId, jobs[i].pid, mot, jobs[i].commande);
                else fprintf(stdout, "[%d] %d %s %s\n", jobs[i].jobsId, jobs[i].pid, mot, jobs[i].commande);
            }
        }
        else {jobs[i].gotSig=false;}
        free(mot);
    }
     if(jobsEnd(jobs,*size)){     
        lastJobsId=0;
        *size=0;
    }
    return 1;
}

int printJob(struct Job* job, int sortie, int* nb_jobs){
    char* mot = malloc(sizeof(char)*11);
        switch (job->status)
        {
            case 0:
                strcpy(mot,"Done      ");     
                job->status=-1;
                --*nb_jobs;
                break;
            case 1:      
                strcpy(mot,"Running   ");
                break;
            case 2:
                strcpy(mot,"Stopped   ");
            break;
            case -2 :
                strcpy(mot,"Killed    ");
                job->status=-1;
                break;
            case 3 : 
                strcpy(mot,"Interrupt ");
                break;
            case 4 : 
                strcpy(mot,"Terminated");
                job->status=-1;
                break;
            default:
                return 1 ;
        }
        if(sortie==1){ fprintf(stdout,"[%d] %d %s %s\n", job->jobsId, job->pid, mot, job->commande); } 
        else if(sortie==2) fprintf(stderr, "[%d] %d %s %s\n", job->jobsId, job->pid, mot, job->commande);    
    free(mot);    
    return 0;
}

int printJobs(struct Job * jobs ,unsigned* jobsSize,int* nbJobs){ 
    for(int i=0;i<*jobsSize;++i){
        if(printJob(&jobs[i],1, nbJobs)==1) return 1;
    }
    //si tout les jobs sont finis alors on free les commandes de tout les du tableau puis on reinitialise les pointeur 
    if(jobsEnd(jobs,*jobsSize)){      
        lastJobsId=0;
        *jobsSize=0;
    }
    return 0;
}