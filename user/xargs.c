#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

void run(char *prog, char *args[]){
    if(fork() == 0){
        exec(prog, args);
        exit(0);
    }
    return;
}

int main(int argc, char *argv[]){
    char buf[2048];
    char *p = buf, *last_p = buf;

    char *argsbuf[128];
    char **p_args = argsbuf;

    for(int i=1; i<argc; i++){
        argsbuf[i-1] = argv[i];
        p_args++;
    }

    char **p_args_stdin = p_args;//start of stdin args

    while(read(0, p, 1) == 1){
        if(*p == ' ' || *p == '\n'){
            *p = '\0';
            *p_args_stdin = last_p;
            p_args_stdin++;
            last_p = p+1;

            if(*p == '\n'){
                *p_args_stdin = 0;//trunc args
                run(argv[1], argsbuf);
                p_args_stdin = p_args;
            }
        }
        p++;
    }

    if(p_args_stdin != p_args){//last line no ' ' and no '\n' 
        *p = '\0';
        *p_args_stdin = last_p;
        p_args_stdin++;
        *p_args_stdin = 0;
        run(argv[1], argsbuf);
    }
    
    while(wait(0) != -1){}
    exit(0);

}
