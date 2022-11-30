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


// Please remember to give write permission to your argv[1] (the image you want map) by using chmod (if it doest not have the write permission by default), otherwise you will fail the map.
int main(int argc, char *argv[])
{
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
	char* d = p;

//START
    // char *os_size;
    // os_size = (char *) malloc(10);

	//OS NAME
    printf("OS Name:");
    for(int i =3; i<11; i++){
        printf("%c",p[i]);
    }
	printf("\n");


	//Label of Disk
	char *disk_label = malloc(sizeof(char));

	for(int i = 0; i<11; i++){
		
		disk_label[i] = d[i+43];
	}

	//if disk label is NULL at the boot sector, go to the root directory
	if(disk_label[0] == ' '){
		d+= 512*19;
		while(d[11] != 0x08){
			d+= 32;
		}
		if((d[11]&0x08)==0x08){
			for(int i = 0; i< 8; i++){
				disk_label[i] = d[i];
			}
		}
	}
	printf("Label of the disk:%s\n", disk_label);
	
	
	//Total size of disk
	
	int total = p[19] + (p[20] << 8);
	int disk_size = total * 512;
	printf("Total size of the disk:%d\n",disk_size);	


	//Free size of disk
	int free_size = 0;
	int sector_count = 

	printf("Free size of the disk:");

	// if( = 0x00){
	// 	free_size ++;
	// }

	printf("\n");



	printf("==============\n");
	printf("The number of files in the disk:\n\n");
	printf("=============\n");

	printf("Free size of the disk:");
	printf("%d",p[16]);
	printf("\n\n");


	printf("Sectors per FAT:");
	printf("%d",p[22]);
	printf("%d",p[23]);
	printf("\n\n");
	
	//p[0] = 0x00; // an example to manipulate the memory, be careful when you try to uncomment this line because your image will be modified
	
	// printf("modified the memory\n");
	munmap(p, sb.st_size); // the modifed the memory data would be mapped to the disk image
	close(fd);
	return 0;
}



//TEST AREA




	// //Number of FAT copy//
	// printf("Number of F
	//Label of Disk
	// char* disk_label;
	// disk_label = (char*) malloc (12);
	
	// for(int i =43; i<54; i++){
    //     int j = 0;
	// 	disk_label[j] = p[i];
	// 	j++;
    // }



	//Free size of disk
	// printf("Free size of the disk:\n\n");
	// printf("Sectors per FAT:\n");