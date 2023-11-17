#include "commandes.internes.h"
#include <readline/readline.h>
#include <readline/history.h>
#define RED_TEXT "\033[1;31m"
#define GREEN_TEXT "\033[1;32m"
#define RESET_COLOR "\033[0m"

int main(){
    int last_back_value = 99;
    char* prompt_buffer = malloc(30*sizeof(char));

}

int evaluate_cmd(const char * cmd){

}

char* maj_prompt(char* path, char* buffer){
    /* "[nb de jobs]path$ " + couleurs */
    
}