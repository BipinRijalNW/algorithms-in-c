CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99
LIBOBJS = list.o stack.o queue.o bst.o hashtable.o sorting.o searching.o

all: algorithms tests

algorithms: demo.o $(LIBOBJS)
	$(CC) $(CFLAGS) -o algorithms demo.o $(LIBOBJS)

tests: test_algorithms.o $(LIBOBJS)
	$(CC) $(CFLAGS) -o tests test_algorithms.o $(LIBOBJS)

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c

queue.o: queue.c queue.h
	$(CC) $(CFLAGS) -c queue.c

bst.o: bst.c bst.h
	$(CC) $(CFLAGS) -c bst.c

hashtable.o: hashtable.c hashtable.h
	$(CC) $(CFLAGS) -c hashtable.c

sorting.o: sorting.c sorting.h
	$(CC) $(CFLAGS) -c sorting.c

searching.o: searching.c searching.h
	$(CC) $(CFLAGS) -c searching.c

demo.o: demo.c list.h stack.h queue.h bst.h hashtable.h sorting.h searching.h
	$(CC) $(CFLAGS) -c demo.c

test_algorithms.o: test_algorithms.c list.h stack.h queue.h bst.h hashtable.h sorting.h searching.h
	$(CC) $(CFLAGS) -c test_algorithms.c

clean:
	rm -f $(LIBOBJS) demo.o test_algorithms.o algorithms tests
