#ifndef JOBS_J
#define JOBS_J
#define MAX_JOBS 100
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <assert.h>
#include <string.h>
struct Job {
    pid_t pid;
    char commande[256];
    int status; // État du job (en cours/1, terminé/0, pause/2, supprimé/-1)
    int jobsId;
};
int printJobsDone(struct Job * jobs,unsigned size,int* nbJobs);
struct Job createJob(pid_t pid,char* cmd,int status);
int printJob(struct Job * jobs ,int jobsSize,int* nbJobs);
void majStatusJobs(pid_t pid,struct Job* jobs,int status,int size);
#endif