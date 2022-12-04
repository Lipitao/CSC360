.phony all:
all: disk

disk: diskinfo.c disklist.c diskget.c diskput.c
	gcc diskinfo.c -o diskinfo
	gcc disklist.c -o disklist
	gcc diskget.c -o diskget
	gcc diskput.c -o diskput

.PHONY clean:
clean:
	-rm -rf *.o *.exe
