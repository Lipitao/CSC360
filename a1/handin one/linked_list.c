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


Node * add_newNode(Node* head, pid_t new_pid, char * new_path){
	// Your code here
	Node* new_node = (Node*) malloc(sizeof(Node));
	new_node->pid  = new_pid;
	new_node->path = new_path;
	new_node -> next = head;
	return new_node;
}


Node * deleteNode(Node* head, pid_t pid){
	// your code here;                              
	
	Node* current = head;
    Node* previous = head;  

	while(current->pid !=pid && current->next!=NULL){
		previous = current;
		current = current->next;
	}
	if(current->pid==pid){
		if(current==head){
			head = current->next;
		}else{
			previous->next = current->next;
		}
		free(current);
	}
	return head;
}  

void printList(Node *node){
	// your code here
	if(node == NULL){
		printf("This node doesnt exist");
		return;
	}
	
	printf("%d:  /home/josephlijintao/CSC360/Assignment1\n",node->pid);

	
	
}


int PifExist(Node *node, pid_t pid){
	// your code here
  	
	Node* current = node;
    
	while(current!= NULL){
		if(current->pid == pid){
			return 1;
		}else{
			current = current->next;
		}
	}
	return 0;
}


