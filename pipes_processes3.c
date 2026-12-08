#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char **argv)
{
    int pipefd1[2];
    int pipefd2[2];
    int pid;


    if (argc != 2)
    {

      fprintf(stderr, "Usage: %s <grep argument>\n", argv[0]);
      return 1;
    }
    char *cat_args[] = {"cat", "scores", NULL};
    char *grep_args[] = {"grep", argv[1], NULL};
    char *sort_args[] = {"sort", NULL};

    if (pipe(pipefd1) == -1 || pipe(pipefd2)== -1)
    {
        perror("pipe");
        return 1;
    }
    pid = fork();
    if (pid < 0)
    {
      perror("fork");
      return 1;
    }
    if (pid == 0)
    {
          int pid2 = fork();
          if (pid2 < 0)
          {
              perror("fork");
              exit(1);
          }

          if (pid2 ==0)
          {
            dup2(pipefd2[0], 0);

            close(pipefd1[0]);
            close(pipefd1[1]);
            close(pipefd2[0]);
            close(pipefd2[1]);

            execvp("sort", sort_args);
            perror("execvp sort");
            exit(1);


          }
          else
          {
            dup2(pipefd1[0],0);
            dup2(pipefd2[1], 1);

            close(pipefd1[0]);
            close(pipefd1[1]);
            close(pipefd2[0]);
            close(pipefd2[1]);

            execvp("grep", grep_args);
            perror("execvp grep");
            exit(1);
          }

    }
    else
    {
        dup2(pipefd1[1],1);


        close(pipefd1[0]);
        close(pipefd1[1]);
        close(pipefd2[0]);
        close(pipefd2[1]);
        
        execvp("cat", cat_args);
        perror("execvp cat");
        exit(1);

    }
    return 0;
}

