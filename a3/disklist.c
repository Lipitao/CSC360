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

// int get_file_size(char* input){
// 	char* d;  //(19*512 = 9728)
// 	d += 9728;
// 	int size = (d[28]&0xFF)+ ((d[29]&0xFF) <<8) + ((d[30]&0xFF) <<16) + ((d[31]&0xFF) <<24);

// 	printf("file size:%d\n",size);
// }


//Reads the file size from the root directory entry.
int get_file_size(char *data, int cur){
	//Get file size
    int size = (((data[cur+28] & 0XF0 >> 4) + (data[cur+28] & 0x0F << 4))) + (((data[cur+29] & 0XF0 >> 4) + (data[cur+29] & 0x0F << 4)) << 8) + (((data[cur+30] & 0XF0 >> 4) + (data[cur+30] & 0x0F << 4)) << 16) + ((data[cur+31] & 0XF0 >> 4) + (data[cur+31] & 0x0F << 4) << 24);
	// int size = (((data[cur+28] & 0XF0 >> 4) + (data[cur+28] & 0x0F << 4))) + (((data[cur+29] & 0XF0 >> 4) + (data[cur+29] & 0x0F << 4)) << 8) + (((data[cur+30] & 0XF0 >> 4) + (data[cur+30] & 0x0F << 4)) << 16) + ((data[cur+31] & 0XF0 >> 4) + (data[cur+31] & 0x0F << 4) << 24);
    

	return size;
}

//Prints out F/D, file size, filename, and creation date and time for root directory files.
void print_list(char *data){
	
	int cur = 19*512;

    while(data[cur] != 0x00){
		if(data[cur] == 0xE5 || (data[cur + 11] & 0x08) == 0x08){
    		cur += 32;
    		continue;
    	}
    	char filename[12];
    	filename[11] = '\0';
    	char file_type;
    	int i;
    	int gg = 0;
    	for(i = 0; i < 8; i++){
    		if(data[cur + i] == ' '){
    			i++;
    			continue;
    		}
    		filename[i] = data[cur + i];
    		gg++;
    	}
    	filename[gg] = '.';
    	gg = 8-gg;
    	
    	for(i = 8; i < 12; i++){
    		filename[i+1-gg] = data[cur + i];
    	}
		if((data[cur + 11] & 0x10) == 0x10){
    		file_type = 'D';
    	} else{
    		file_type = 'F';
    	}

    	int file_size = get_file_size(data, cur);

		printf("%c %10d %20s ", file_type, file_size, filename);

		print_date_time(data + cur);

   		cur += 32;
    }
    return;
}


// Please remember to give write permission to your argv[1] (the image you want map) by using chmod (if it doest not have the write permission by default), otherwise you will fail the map.
int main(int argc, char *argv[]){
	int fd;
	struct stat sb;

	fd = open(argv[1], O_RDWR);
	fstat(fd, &sb);
	printf("Size: %lu\n\n", (uint64_t)sb.st_size);

	char * p = mmap(NULL, sb.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0); // p points to the starting pos of your mapped memory
	if (p == MAP_FAILED) {
		printf("Error: failed to map memory\n");
		exit(1);
	}
	
	print_list(p);


    //p[0] = 0x00; // an example to manipulate the memory, be careful when you try to uncomment this line because your image will be modified
	
	// printf("modified the memory\n");
	munmap(p, sb.st_size); // the modifed the memory data would be mapped to the disk image
	close(fd);
	return 0;
}