#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <wait.h>

//maximum numbers of allowed arguments for the assignments sake
const int MaxArg = 50;

//function will return the number of arguments parsed from the line
//also will fill the array with arguments
int parser(char* line, char* args[])
{
	int argCount = 0;

	//split line into pieces
	//based on delimiter character
	//split line at every space ' ' or tab '\t'
	char* arg = strtok(line, " \t"); //the first argument

	//keep looking while arg != NULL && not reached max limit for arguments
	while (arg  && argCount < MaxArg - 1)
	{
		args[argCount++] = arg;

		//passing NULL, we continur tokenizing the string
		//where we left off last time
		arg = strtok(NULL, " \t"); 
	}
	//adding NULL pointer at the end marking the end of the array
	//to let know where the argument list stops
	args[argCount] = NULL;
	return argCount;
}
int main()
{
	char* line = NULL; //pointer to store the input line
	size_t size = 0; // variable holding buffer size
	while(1) 
	{
		printf("GG$ ");

		//getlin() reads an entire line of inpur from stin, storing
		//the input in line
		//chose this as it automatically allocates memory
		// for line as needed, number of characters read is returnede
		ssize_t len = getline(&line, &size, stdin);
		if(len == -1)//incase of read error
		{
			printf("\n");
			break;
		}
		//check the last char of the line
		//if it is a new line char remove it
		if(len > 0 && line[len-1] == '\n')
		{
			line[len -1] = '\0';
		}
		//if the user just pressed enter
		if(line[0] == '\0')
		{
			//go back to the start of while loop
			continue;
		}

		char *args[MaxArg]; //array of arguments, MacArgs = max num of arguments
		int totalArgs = parser(line, args);

		//if user entered exit, exit
		if(strcmp(line, "exit") == 0)
                {
                        break;
                }
		if (totalArgs == 0)
		{
			//go back to start of the loop, either enter pressed or only white spaces
			continue;
		}
		//pid_t = data type for process id
		pid_t pid = fork();
		if(pid < 0)
		{
			perror("fork"); //fork failed, loop again
			continue;
		}
		//fork return 0 for child process
		//this is the child process
		if(pid == 0)
		{
			execvp(args[0], args);
			//fprintf() specifies where you print
			//stderr: print to error stream 
			fprintf(stderr, "%s: command not found\n", args[0]);
			//perror("execvp"); //only runs if exec fails
			_exit(127); //i
		}

		//parent process
		else
		{
			//store the status code for how child finished
			int status;
			//wait for the child to finish
			//exit info of the child written in the status variable
			wait(&status);
		}
	}
	free(line); //freeing the memory for the line
	return 0;
}
