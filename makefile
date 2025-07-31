#makeile 

CFLAGS := -Wall -Wextra -Wswitch-enum  -std=c11  -pedantic 
CC := gcc 
LIBS := 


pm: main.c 
	$(CC) $(CFLAGS) -o pm  main.c $(LIBS)

clean:
	rm *.exe 
