#ifndef JOBS_J
#define JOBS_J
#define MAX_JOBS 100
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>

struct Job {
    pid_t pid; 
    char commande[256];
    int status; // État du job (running/1, done/0, stopped/2, supprimé/-1, killed/-2, interrupt/3, terminated/4)
    int jobsId;
};
int printJobsDone(struct Job * jobs,unsigned size,int* nbJobs, int original_stdout);
struct Job createJob(pid_t pid,char* cmd,int status);
int printJob(struct Job * jobs ,int jobsSize,int* nbJobs, int original_stdout);
void majStatusJobs(pid_t pid,struct Job* jobs,int status,int size);
#endif