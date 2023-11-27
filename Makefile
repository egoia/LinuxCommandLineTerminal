CC = gcc
CFLAGS = -Wall
DEPS = commandes.h
EXEC = jsh
OBJS = jsh.c commandes.c

all : $(EXEC)

%.o : %.c $(DEPS)
	   $(CC) $(CFLAGS) -c $< -lreadline

jsh : $(OBJS)
		$(CC) $(CFLAGS) -o $@ $^ -lreadline

run : 
	./jsh

test : 
	valgrind ./jsh

clean:
	rm -rf $(EXEC) *.o