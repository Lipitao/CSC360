#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>
#include "linked_list.h"

Node* head = NULL;


void func_BG(char **cmd){
  	//Your code here;
    pid_t pd = fork();

    if(pd==0){
      execvp(cmd[1],&cmd[1]);
      exit(1);
    }
    else if(pd >0){
      
      head = add_newNode(head, pd, strdup(cmd[1]));
      sleep(1);
    }
    else{
      printf("error");
    }
}

void func_BGlist(char **cmd){
	//Your code here;
  int num =0;
  Node* cur = head;

  while((cur)!=NULL){
    printList(cur);
    num++;
    cur=cur->next;
  }

  printf("Total background jobs: %d \n", num);
}


void func_BGkill(char * str_pid){
	//Your code here
  int finished = atoi(str_pid);


  if(PifExist(head, finished)==0){
    printf("The process %d does not exist\n",finished);
    return;
  }else{
    kill(finished, SIGTERM);
    printf("The process %d has been killed\n",finished);
    head = deleteNode(head, finished);
    return;
  }
}


void func_BGstop(char * str_pid){
	//Your code here
  int finished_2 = atoi(str_pid);
  
  // atoi(str_pid);
  if(PifExist(head, finished_2)==0){
    printf("The process %d does not exist\n",finished_2);
    return;
  }else{
    kill(finished_2, SIGSTOP);
    printf("The process %d has been stoped\n",finished_2);
    return;
  }
}


void func_BGstart(char * str_pid){
	//Your code here
  // atoi(str_pid);
  // kill(str_pid,SIGCONT);
  int finished_3 = atoi(str_pid);
  
  // atoi(str_pid);
  if(PifExist(head, finished_3)==0){
    printf("The process %d does not exist\n",finished_3);
    return;
  }else{
    kill(finished_3, SIGCONT);
    printf("The process %d has been restarted\n",finished_3);
    return;
  }  

}
void func_pstat(char * str_pid){
	//Your code here
  int data = atoi(str_pid);  //transfer the given string pid to the int style
  
  //set up the variables

  char status_print[64];      
  char stat_print[64];

  double rss;
  double stime;
  double utime;

  char File_read_status[200];
  char File_read_stat[200];

  char storage[200];
  char second_storage[200];
  char comm[100];
  char state[100];

  //find the path of the file
  sprintf(status_print,"/proc/%d/status",data);
  sprintf(stat_print,"/proc/%d/stat",data);
  
  //open the file
  FILE* status_open = fopen(status_print, "r");
  FILE* stat_open = fopen(stat_print,"r");

  
  //check whether the file are empty

  if(status_open == NULL || stat_open == NULL){
    printf("Error! One or more file is empty \n");
    return;
  } else {
    printf("3");
    for(int i=0; i<= 56; i++){
      fgets(File_read_status, 200, status_open);
      if(i==54){
        strcpy(storage, File_read_status);
      }else if(i==55){
        strcpy(second_storage, File_read_status);
      }
    }
  }
  //read the file by line
  fgets(File_read_stat, 200, stat_open);



  char * token = strtok(File_read_stat, " ");


  int count =1;
  while(token!= NULL){
    if(count==2){
      strcpy(comm, token);
    }else if(count ==3){
      strcpy(state,token);
    }else if(count ==14){
      char * utime_pointer;
      utime = strtod(token, &utime_pointer);
      utime = utime / sysconf(_SC_CLK_TCK);
    }else if(count == 15){
      char * stime_pointer;
      stime = strtod(token, &stime_pointer);
      stime = stime / sysconf(_SC_CLK_TCK);
    }else if(count ==24){
      char * rss_pointer;
      rss = strtod(token, &rss_pointer);
    }
    count++;
    token = strtok(NULL, " ");
  }

  fclose(status_open);
  fclose(stat_open);
  printf("comm: %s \n", comm);
  printf("state: %s \n", state);
  printf("utime:%0.4f \n", utime);
  printf("stime:%0.4f \n", stime);
  printf("rss: %0.4f \n",rss);
  printf("voluntary ctxt switches: %s \n", storage);
  printf("nonvoluntary ctxt switches: %s \n", second_storage);
  

}

 
int main(){
    char user_input_str[50];
    while (true) {
      printf("Pman: > ");
      if (fgets(user_input_str, sizeof user_input_str, stdin) == NULL) break;
      //printf("User input: %s \n", user_input_str);
      char * ptr = strtok(user_input_str, " \n");
      if(ptr == NULL){
        continue;
      }
      char * lst[50];
      int index = 0;
      lst[index] = ptr;
      index++;
      while(ptr != NULL){
        ptr = strtok(NULL, " \n");
        lst[index]=ptr;
        index++;
      }

      if (strcmp("bg",lst[0]) == 0){
        func_BG(lst);
      } else if (strcmp("bglist",lst[0]) == 0) {
        func_BGlist(lst);
      } else if (strcmp("bgkill",lst[0]) == 0) {
        func_BGkill(lst[1]);
      } else if (strcmp("bgstop",lst[0]) == 0) {
        func_BGstop(lst[1]);
      } else if (strcmp("bgstart",lst[0]) == 0) {
        func_BGstart(lst[1]);
      } else if (strcmp("pstat",lst[0]) == 0) {
        func_pstat(lst[1]);
      } else if (strcmp("",lst[0]) == 0){
        continue;
      } else if (strcmp(" ",lst[0]) == 0){
        continue;
      } else if (strcmp("q",lst[0]) == 0) {
        printf("Bye Bye \n");
        exit(0);
      } else {
        printf("Invalid input\n");
        
      }
    }

  return 0;
}

