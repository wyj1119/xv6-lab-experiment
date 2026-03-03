#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
/*
     这里注意文件描述符是进程独立的，比如，父进程的管道pipe[2]在fork作用下复制给了子进程，
 在子进程中关闭了pipe[1]写端，并不会影响父进程在pipe[1]写数据。管道的写端有一个引用计数，
 只有当所有指向写端的文件描述符都关闭时，管道的写端才会真正关闭。子进程关闭它的写端只是减少了引用计数，
 但父进程的写端仍然打开，所以管道的写端不会关闭。读端同理。
 
 fork()创建子进程时，父进程 "打开的" 文件描述符（包括管道的读写端）会被复制到子进程中。
*/
 typedef union{
    int num_i;
    char num_c[4];
}int_char4;

void sub_progress(int fd_left_r){
    int_char4 left_first_num;
    int_char4 buf;
    read(fd_left_r, &left_first_num.num_c, 4);
    printf("prime %d\n",left_first_num.num_i);

    if(read(fd_left_r, &buf.num_c, 4)==4){
        int pnew[2];
        pipe(pnew);
        write(pnew[1], &buf.num_c, 4);

        if(fork()==0){
            close(pnew[1]);
            sub_progress(pnew[0]);
        }
        else{
            close(pnew[0]);

            while(read(fd_left_r, &buf.num_c, 4)==4){
                if(buf.num_i%left_first_num.num_i != 0)
                    write(pnew[1], &buf.num_c, 4);
            }
            close(fd_left_r);
            close(pnew[1]);
            wait(0);
        }
        
    }
    else{
        close(fd_left_r);
        exit(0);
    }
}

int main(int argc, char *argv[]){

    int pfeed[2];
    pipe(pfeed);

    if(fork() == 0){
        close(pfeed[1]);
        sub_progress(pfeed[0]);
    }else{
        close(pfeed[0]);

        int_char4 i;
        for(i.num_i=2; i.num_i<=35; i.num_i++){
            write(pfeed[1], &i.num_c, 4);
        }
        close(pfeed[1]);
        wait(0);
    }
    exit(0);
}

 