Name: Jintao(Joseph) Li
V-Number: V00932831
Section Number: CSC360 A01

There are 5 files handed in
	main.c
	linked_list.c
	linked_list.h
	Makefile
	test.c
	
First, have to compile the file by the command "gcc main.c -o main"

However, we need the test.c file to test the methods in main.c 

So we need to compile file by command "gcc test.c -o test"

Then use the command "./main"

The "Pman >" will shown

First, we can use "bglist" to check whether any process exist.

Secondly, we can use "bg ./test" to process test

Thirdly, use "bglist" again, to check the status of test and the pid of bglist

Fourly, use "bgstop pid" to stop the test process

Fifth, use another terminal to check the status of test, use "ps -aux" to check the status, the status of the test should be T+

Sixth, use "bgstart pid" to restart the test, refresh the "ps -aux", the status will turn S+

Finally, use "bgkill pid" to kill the test process. The status of test will turn Z+

Then use "bglist", there will be no process there.
