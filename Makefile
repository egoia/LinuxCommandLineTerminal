CC = gcc
CFLAGS = -Wall
DEPS = commandes_internes.h
EXEC = jsh
OBJS = jsh.c commandes_internes.c

all : $(EXEC)

%.o : %.c $(DEPS)
	   $(CC) $(CFLAGS) -c $< -lreadline

jsh : $(OBJS)
		$(CC) $(CFLAGS) -o $@ $^ -lreadline

run : 
	./jsh

clean:
	rm -rf $(EXEC) *.o