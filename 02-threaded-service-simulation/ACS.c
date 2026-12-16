#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/time.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>

typedef struct customer{ 
    /// use this struct to record the customer information read from customers.txt
    int user_id;
	int class_type; //0 represent eco class, 1 represent business class
	int service_time;
	int arrival_time;
    struct customer* next;
} customer;

typedef struct clerk{
    int clerk_id;
    int status; // 0 : idle, 1: busy
    struct clerk* next;
}clerk;

typedef struct Queue{
    customer* head;
    customer* tail;
} Queue;

typedef struct clerk_Queue{
    clerk* head;
    clerk* tail;
} clerk_Queue;

//global variables
int clerkNum = 5;
int business_queue_count = 0;
int eco_queue_count=0;

int business_num = 0;
int eco_num = 0;
int total_num = 0;

double bus_wait_time = 0;
double eco_wait_time = 0;
double total_wait_time = 0;

double business_queue_enter_time;
double eco_queue_enter_time;

double avr_time =0;
double bus_avr_time = 0;
double eco_avr_time = 0;

//declaration
void* clerk_entry(void * customer);
void* customer_entry(void * clerkNum);
pthread_mutex_t business_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t eco_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t start_time_mtex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t business_convar = PTHREAD_COND_INITIALIZER;
pthread_cond_t eco_convar = PTHREAD_COND_INITIALIZER;
Queue business_queue;
Queue eco_queue;
clerk_Queue clerk_queue;




void enqueue(Queue* qq, customer* cus){
    if(cus==NULL){
        printf("Error! Invalid customer Info");
        return;
    }
    cus->next = NULL;
    //if queue is empty
    if(qq->head == NULL){
        qq-> head = cus;
        qq->tail = cus;
    }else{
        qq->tail->next = cus;
        qq->tail = cus;
    }
}

void clerk_enqueue(clerk_Queue* clerk_qq, clerk* clerk_cus){
    if(clerk_cus==NULL){
        printf("Error! Invalid clerk Info");
        return;
    }
    clerk_cus->next = NULL;
    //if queue is empty
    if(clerk_qq->head == NULL){
        clerk_qq-> head = clerk_cus;
        clerk_qq->tail = clerk_cus;
    }else{
        clerk_qq->tail->next = clerk_cus;
        clerk_qq->tail = clerk_cus;
    }
}

void dequeue(Queue* qq){
    qq->head = qq->head->next;
}

clerk* clerk_dequeue(clerk_Queue* clerk_qq){
    clerk* tep = clerk_qq->head;
    clerk_qq->head = clerk_qq->head->next;
    return tep;
}

void createQueue(Queue* newqq){
    
    newqq->head = NULL;
    newqq->tail = NULL;
}

void clerk_createQueue(clerk_Queue* clerk_newqq){
    
    clerk_newqq->head = NULL;
    clerk_newqq->tail = NULL;
}

void printQueue(Queue* newqq) {
    customer* tempNode = newqq->head;
    while(tempNode != NULL) {
        printf("The current id %d\n", tempNode->user_id);
        tempNode = tempNode->next;
    } 
}

void clerk_printQueue(clerk_Queue* clerk_newqq) {
    clerk* clerk_tempNode = clerk_newqq->head;
    for(int i =0; i<5; i++){
        printf("%d\n",clerk_newqq->head->clerk_id);
        clerk_newqq->head = clerk_newqq->head->next;

    }
    return;
}

int clerk_isEmpty(clerk_Queue* checker){
    if (checker->head==NULL){
        return 1;
    }else{
        return 0;
    }
}

// the given get time method
struct timeval start_time; // simulation start time
double getCurrentSimulationTime(){

	struct timeval cur_time;
	double cur_secs, init_secs;
	
	pthread_mutex_lock(&start_time_mtex);
	init_secs = (start_time.tv_sec + (double) start_time.tv_usec / 1000000);
	pthread_mutex_unlock(&start_time_mtex);
	
	gettimeofday(&cur_time, NULL);
	cur_secs = (cur_time.tv_sec + (double) cur_time.tv_usec / 1000000);
	
	return cur_secs - init_secs;
}


//THREAD PART

void* customer_entry(void * cus){
    
    // clerk_printQueue(&clerk_queue);


    customer * myinfo = (customer *) cus;

    clerk* serving;

    usleep(myinfo->arrival_time * 1000000);
    
    fprintf(stdout, "A customer arrives: customer ID %2d. \n", myinfo->user_id);

    /* Enqueue operation: get into either business queue or economy queue by using p_myInfo->class_type*/

    //ECO CLASS
    pthread_mutex_lock(&eco_mutex);
    if(myinfo->class_type == 0){
        
        enqueue(&eco_queue, myinfo);
        eco_queue_count++;
        eco_num ++;
        eco_queue_enter_time = getCurrentSimulationTime();
        printf("A customer enters a queue: the queue ID %1d, and length of the queue %2d. \n", myinfo->class_type, eco_queue_count);
 
        if(clerk_isEmpty(&clerk_queue)){
            pthread_cond_wait(&eco_convar, & eco_mutex);
        }

        if(myinfo->user_id== eco_queue.head->user_id){
            
            dequeue(&eco_queue);
            serving = clerk_dequeue(&clerk_queue);
            
            eco_queue_count--;
            
        }
            
        pthread_mutex_unlock(&eco_mutex);

        double eco_queue_start_serve =getCurrentSimulationTime();

        eco_wait_time += (eco_queue_start_serve - myinfo->arrival_time);

        printf("clerk starts serving a customer: start time %.2f, the customer ID %2d, the clerk ID %1d. \n", eco_queue_start_serve, myinfo->user_id, serving->clerk_id);
        usleep(myinfo->service_time*1000000);


        double end_time = getCurrentSimulationTime();
        printf("A clerk finishes serving a customer: end time %.2f, the customer ID %2d, the clerk ID %1d. \n",end_time,myinfo->user_id,serving->clerk_id);
        
        
        clerk_enqueue(&clerk_queue, serving);

        pthread_cond_signal(&eco_convar);

        pthread_exit(0);

    
    //BUSINESS CLASS OPERATION
    }else{
        enqueue(&business_queue, myinfo);
        business_queue_count++;
        business_num ++;
        business_queue_enter_time = getCurrentSimulationTime();

        printf("A customer enters a queue: the queue ID %1d, and length of the queue %2d. \n", myinfo->class_type, business_queue_count);

        if(clerk_isEmpty(&clerk_queue)){
            pthread_cond_wait(&eco_convar, & eco_mutex);
        }

        if(myinfo->user_id== business_queue.head->user_id){
            
            dequeue(&business_queue);
            serving = clerk_dequeue(&clerk_queue);

            business_queue_count--;

            
        }
       
        pthread_mutex_unlock(&eco_mutex);


        double business_queue_start_serve = getCurrentSimulationTime();

        bus_wait_time += (business_queue_start_serve - myinfo->arrival_time);

        printf("clerk starts serving a customer: start time %.2f, the customer ID %2d, the clerk ID %1d. \n", business_queue_start_serve, myinfo->user_id, serving->clerk_id);
        usleep(myinfo->service_time*1000000);
        double end_time = getCurrentSimulationTime();
        printf("A clerk finishes serving a customer: end time %.2f, the customer ID %2d, the clerk ID %1d. \n",end_time,myinfo->user_id,serving->clerk_id);
        clerk_enqueue(&clerk_queue, serving);

        pthread_cond_signal(&eco_convar);

        pthread_exit(0);

    }
}

int main(int argc, char* argv[]){
    //the mix of all methods and get the result
    char *file_name;
    createQueue(&business_queue);
    createQueue(&eco_queue);
    clerk_createQueue(&clerk_queue);
    gettimeofday(&start_time, NULL); // record simulation start time

    //if there are not two input, print the error message and return
    if(argc != 2){
        printf("Input File Error");
        return 0;
    }

    file_name = argv[1];

    //set up the space for the data
    char read_customer_num [10];
    char read_data [50];

    FILE* file_read = fopen(file_name, "r");
    
    if(file_read == NULL){
        printf("The given file is empty");
        return 0;
    }

    // print the numbers of customers
    fgets(read_customer_num, 10, file_read);

    // printf("%s",read_customer_num);

    // define the properities of cutomer
    int user_id, class_type, arrival_time, service_time;

    //allot the size for customer category -- "cus"
    int customer_count = atoi(read_customer_num);
    if (customer_count <= 0) { fclose(file_read); return 1; }
    customer cus[customer_count];

    // print each line's data
    int count = 0;
    while(fgets(read_data, 50,file_read)!=NULL){
        
        // same function as the one below
        // printf("%s",read_data);

        int details = sscanf(read_data, "%d:%d,%d,%d", &user_id, &class_type,&arrival_time, &service_time);
        if (details != 4) continue;
        if (count >= customer_count) { fclose(file_read); return 1; }
        
        // test if the sscanf method get the data successfully
        // printf("%d:%d,%d,%d\n", user_id, class_type, arrival_time, service_time);

        cus[count].user_id = user_id;
        cus[count].class_type = class_type;
        cus[count].arrival_time = arrival_time/10.0;
        cus[count].service_time = service_time/10.0;

        count++;    
    }

    fclose(file_read);
    if (count != customer_count) return 1;

    //create thread
    pthread_t clerk_set[clerkNum];
    pthread_t customer_set[atoi(read_customer_num)];

    //create clerk queue
    clerk ck[clerkNum];

    for(int i=0; i<5; i++){
        ck[i].clerk_id= i+1;
        ck[i].status= 0;

        clerk_enqueue(&clerk_queue, &ck[i]);
    }
    // clerk_printQueue(&clerk_queue);

    //create customer threads
    for(int i =0;i<atoi(read_customer_num);i++){
        pthread_create(&customer_set[i], NULL, customer_entry, (void *)&cus[i]);
    }

    //free all the threads
    for(int i =0;i<atoi(read_customer_num);i++){
        pthread_join(customer_set[i], NULL);
    }

    total_num = business_num + eco_num;
    total_wait_time = bus_wait_time +eco_wait_time;

    avr_time = total_wait_time / total_num;
    bus_avr_time = bus_wait_time / business_num;
    eco_avr_time = eco_wait_time / eco_num;

    printf("The average waiting time for all customers in the system is: %.2f seconds. \n", avr_time);
    printf("The average waiting time for all business-class customers is: %.2f seconds. \n", bus_avr_time);
    printf("The average waiting time for all economy-class customers is: %.2f seconds. \n", eco_avr_time);


    
}