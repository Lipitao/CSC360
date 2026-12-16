#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define timeOffset 14 //offset of creation time in directory entry
#define dateOffset 16 //offset of creation date in directory entry
int getLogicalCluster(char* data);
char* p;


void print_date_time(char * directory_entry_startPos){
	
	int time, date;
	int hours, minutes, day, month, year;
	
	time = *(unsigned short *)(directory_entry_startPos + timeOffset);
	date = *(unsigned short *)(directory_entry_startPos + dateOffset);
	
	//the year is stored as a value since 1980
	//the year is stored in the high seven bits
	year = ((date & 0xFE00) >> 9) + 1980;
	//the month is stored in the middle four bits
	month = (date & 0x1E0) >> 5;
	//the day is stored in the low five bits
	day = (date & 0x1F);
	
	printf("%d-%02d-%02d ", year, month, day);
	//the hours are stored in the high five bits
	hours = (time & 0xF800) >> 11;
	//the minutes are stored in the middle 6 bits
	minutes = (time & 0x7E0) >> 5;
	
	printf("%02d:%02d\n", hours, minutes);
	
	return ;	
}

static unsigned int bytes_per_sector;

void remove_spaces(char* data){
    char* fixed = data;
    do{
    	while (*fixed == ' '){
            ++fixed;
        }
    }while (*data++ = *fixed++);
}

//Get the file size
int get_file_size(char *data, int cur){
	//Get file size
    int size = (((data[cur+28] & 0XF0 >> 4) + (data[cur+28] & 0x0F << 4))) + (((data[cur+29] & 0XF0 >> 4) + (data[cur+29] & 0x0F << 4)) << 8) + (((data[cur+30] & 0XF0 >> 4) + (data[cur+30] & 0x0F << 4)) << 16) + ((data[cur+31] & 0XF0 >> 4) + (data[cur+31] & 0x0F << 4) << 24);
	
	return size;
}

//Get the logical cluster
int getLogicalCluster(char* data){
	
	int clr = data[26] + (data[27] << 8);
	return clr;
}

//print the sub_dir
void sub_dir(char* data, int logical_cluster){
	
	int cur = (logical_cluster + 31) * 512; 
	int cluster = data[cur +26] + ((data[cur+27])<<8);
	int sub_count = 0;
	int subArray[224];
	char* subFileName = calloc(1,sizeof(char)*8);
	char* Dname = malloc(sizeof(char));

	while(data[cur] != 0x00){
		if(data[cur] == 0xE5 || (data[cur + 11] & 0x08) == 0x08 || data[cur] == '.' || cluster == 1 || cluster == 0){
    		cur += 32;
    		continue;
    	}

    	char *filename = malloc(sizeof(char)); 
    	char type;
    	int i = 0;
		int g = 0;

    	for(i = 0; i < 8; i++){
    		if(data[cur + i] == ' '){
    			continue;
    		}
    		filename[i] = data[cur + i];
    		g++;
    	}
    	filename[g] = '.';
    	g = 8-g;
    	
    	for(i = 8; i < 12; i++){
    		filename[i+1-g] = data[cur + i];
    	}

    	// for(i = 0; i < 3; i++){
    	// 	filename[i+9] = data[cur + 9 + i];
    	// }
		
		//process the data based on the type
		if((data[cur + 11] & 0x10) == 0x10){
			subArray[sub_count] = cur;
    		type = 'D';
			sub_count++;
    	} else{
    		type = 'F';
    	}

    	int file_size = get_file_size(data, cur);
		remove_spaces(filename);

		//print the details of the file
		
		
		printf("%c %10d %20s   ",type, file_size, filename);
		print_date_time(data + cur);
		
   		cur += 32;
	}
	printf("==================\n");

	for(int i = 0; i < sub_count; i++) {
		int position = subArray[i];
		
		//alloct the memory for the sub file name
		char* subFileName = calloc(1,sizeof(char)*8); 
		
		for(int j = 0; j < 8; j++){
    		if(data[position + j] == ' '){
    			continue;
    		}
    		subFileName[j] = data[position + j];
			// Dname[j] = data[position + j];
    	} 
		int logical_cluster = getLogicalCluster(p + position);
		// printf("%d==================\n",Dname);
		sub_dir(data,logical_cluster);
	}

}

//print out file/directory, file size, filename, creation date and times
void print_list(char *data){
	
	int cur = 19*512;
	int sub_count = 0;
	int subArray[224];
	char* subFileName = calloc(1,sizeof(char)*8);
	char* Dname = malloc(sizeof(char));

	//if not empty
    while(data[cur] != 0x00){
		if(data[cur] == 0xE5 || (data[cur + 11] & 0x08) == 0x08){
    		cur += 32;
    		continue;
    	}
    	char *filename = malloc(sizeof(char)); 
    	char type;
    	int i = 0;
		int g = 0;

    	for(i = 0; i < 8; i++){
    		if(data[cur + i] == ' '){
    			continue;
    		}
    		filename[i] = data[cur + i];
    		g++;
    	}
    	filename[g] = '.';
    	
    	g = 8-g;
    	
    	for(i = 8; i < 12; i++){
    		filename[i+1-g] = data[cur + i];
    	}

    	// for(i = 0; i < 3; i++){
    	// 	filename[i+9] = data[cur + 9 + i];
    	// }
		
		//process the data based on the type
		if((data[cur + 11] & 0x10) == 0x10){
			subArray[sub_count] = cur;
    		type = 'D';
			sub_count++;
    	} else{
    		type = 'F';
    	}

    	int file_size = get_file_size(data, cur);

		remove_spaces(filename);

		//print the details of the file
		printf("%c %10d %20s   ",type, file_size, filename);

		print_date_time(data + cur);
		
		
   		cur += 32;
    }
	printf("==================\n");
	for(int i = 0; i < sub_count; i++) {
		int position = subArray[i];
		
		//alloct the memory for the sub file name
		char* subFileName = calloc(1,sizeof(char)*8); 
		
		for(int j = 0; j < 8; j++){
    		if(data[position + j] == ' '){
    			continue;
    		}
    		subFileName[j] = data[position + j];
			// Dname[j] = data[position + j];
    	} 
		int logical_cluster = getLogicalCluster(p + position);
		// printf("%d==================\n",Dname);
		sub_dir(data,logical_cluster);
	}

    return;
}



// Please remember to give write permission to your argv[1] (the image you want map) by using chmod (if it doest not have the write permission by default), otherwise you will fail the map.
int main(int argc, char *argv[]){
	int fd;
	struct stat sb;

	fd = open(argv[1], O_RDWR);
	fstat(fd, &sb);
	// printf("Size: %lu\n\n", (uint64_t)sb.st_size);

	p = mmap(NULL, sb.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0); // p points to the starting pos of your mapped memory
	if (p == MAP_FAILED) {
		printf("Error: failed to map memory\n");
		exit(1);
	}
	
	printf("root\n");
	printf("==================\n");
	print_list(p);


    //p[0] = 0x00; // an example to manipulate the memory, be careful when you try to uncomment this line because your image will be modified
	
	// printf("modified the memory\n");
	munmap(p, sb.st_size); // the modifed the memory data would be mapped to the disk image
	close(fd);
	return 0;
}