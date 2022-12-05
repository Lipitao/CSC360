#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <ctype.h>

#define timeOffset 14 //offset of creation time in directory entry
#define dateOffset 16 //offset of creation date in directory entry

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

//Get the file size
int get_file_size(char *data, int cur){
	//Get file size
    int size = (((data[cur+28] & 0XF0 >> 4) + (data[cur+28] & 0x0F << 4))) + (((data[cur+29] & 0XF0 >> 4) + (data[cur+29] & 0x0F << 4)) << 8) + (((data[cur+30] & 0XF0 >> 4) + (data[cur+30] & 0x0F << 4)) << 16) + ((data[cur+31] & 0XF0 >> 4) + (data[cur+31] & 0x0F << 4) << 24);
	
	return size;
}

int get_file(char* data, char* input_file){
	int cur = 19*512;

	while(data[cur]!= 0x00){
		if(data[cur] == 0xE5 || (data[cur + 11] & 0x08) == 0x08){
    		cur += 32;
    		continue;
    	}
		
		char *filename = malloc(sizeof(char)); 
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

		int attr = data[cur + 11];
    	if(attr == 0x0F || filename[0] == 0x00 || filename[0] == 0xE5 || (attr & 0x08) == 0x08){
    		cur += 32;
    		continue;
    	}

		//compare the filename with the input file name
		if(strcmp(input_file, filename) == 0){
			return cur;
		}

		cur+= 32;

	}
	//if does not find the file, return 0
	return 0;
}

void capitalize(char* cap_re_file){
	int i = 0;
	while(cap_re_file[i]) {
      	cap_re_file[i] = toupper(cap_re_file[i]);
      	i++;
   	}
}

int get_total_sector(char* data){
	int total_sector = data[19] + (data[20] << 8);
	return total_sector;
}

int check_free(char* data){
	
	int free_size = 0;
	int total = get_total_sector(data);

	for(int i =2; i<total-31; i++){
		int check_num;
		
		if(i % 2 ==0){
			int min = data[512 + 1 + (3*i/2)] & 0x0F;
			int addition = data[512 + (3*i/2) ] & 0xFF;
			check_num = (min << 8) + addition;
		}else{
			int max = data[512 + (3*i/2)] & 0xF0;
			int addition = data[512 +1 + (3*i/2)] & 0xFF;
			check_num = (max >>4) + (addition << 4);
		}

		if(check_num == 0x00){
			free_size ++;
		}
	}

	free_size = free_size*512;
	printf("Free size of the disk: %d\n\n",free_size);
}

//check number from fat
int check_fat(char* data, int i){

	int check_num;
		
	if(i % 2 ==0){
		int min = data[512 + 1 + (3*i/2)] & 0x0F;
		int addition = data[512 + (3*i/2) ] & 0xFF;
		check_num = (min << 8) + addition;
	}else{
		int max = data[512 + (3*i/2)] & 0xF0;
		int addition = data[512 +1 + (3*i/2)] & 0xFF;
		check_num = (max >>4) + (addition << 4);
	}

	// if(check_num == 0x00){
	// 	check_num ++;
	// }
	return check_num;
}

void output_file(char* data, char* input_file, int size, int clu){
	FILE* output;
	int new_clu = check_fat(data, clu);

	//write the file into the output file
	output = fopen(input_file, "w");

	while(0xFFF != new_clu){
		int cur = (clu + 31) * 512;
		for(int i =0; i< 512; i++){
			fputc(data[cur + i], output);
		}
		clu = new_clu;
		new_clu = check_fat(data, clu);
	}

	int g;
	int cur = (clu + 31) * 512;

	int left = size - (size / 512) *512;

	for(g = 0; g < left; g++){
		fputc(data[cur + g], output);
	}

	// close the output file
	fclose(output);
	return;
}

// Please remember to give write permission to your argv[1] (the image you want map) by using chmod (if it doest not have the write permission by default), otherwise you will fail the map.
int main(int argc, char *argv[]){
	int fd;
	char* input_file = argv[2];
	struct stat sb;
	struct stat file_stat;

	fd = open(argv[1], O_RDWR);
	fstat(fd, &sb);
	// printf("Size: %lu\n\n", (uint64_t)sb.st_size);

	char* p = mmap(NULL, sb.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0); // p points to the starting pos of your mapped memory
	if (p == MAP_FAILED) {
		printf("Error: failed to map memory\n");
		exit(1);
	}
	
	//special cases from part 3 - diskget

	//exit if the input image is NULL
	if(argv[1] == NULL){
		printf("Image not found\n");
		exit(1);
	}

	//exit if the input file is NULL
	if(argv[2] == NULL){
		printf("File not found\n");
		exit(1);
	}

	// exit if reach the filesize value
	if (stat(argv[1], &file_stat) == -1) {
        perror("reach the filesize value\n");
        exit(1);
    }

	// exit if does not find the the file
	if (get_file(p, input_file) == 0){
		printf("File not found\n");
		exit(1);
	}

	//if the input passes all requirements
	//Capitalize the filename
	capitalize(input_file);

	//start to copy the file
	int result;
	result = get_file(p, input_file);
	printf("File has been copied\n\n");

	//exit file if cannot found
	if(result == 0){
		printf("File not found\n");
		exit(1);
	}else{ //process the file
		int size = get_file_size(p, result);
		int log_c = p[26 + result] + (p[27+ result]<<8) & 0xFF;
		output_file(p, input_file, size, log_c);
	}

	//special cases from part 3 - diskget

    //p[0] = 0x00; // an example to manipulate the memory, be careful when you try to uncomment this line because your image will be modified
	
	// printf("modified the memory\n");
	munmap(p, sb.st_size); // the modifed the memory data would be mapped to the disk image
	close(fd);
	return 0;
}