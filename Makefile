#
 #
 #                     Makefile
 #
 #     Assignment: UM
 #     Authors:    Carter Ng-Yu, Flora Xu
 #     Date:       11/17/2025
 #
 #     Purpose:    Makefile for um project
 #
#

CC = gcc

IFLAGS  = -I/comp/40/build/include -I/usr/sup/cii40/include/cii
CFLAGS  = -g -std=gnu99 -Wall -Wextra -Werror -pedantic $(IFLAGS)
LDFLAGS = -g -L/comp/40/build/lib -L/usr/sup/cii40/lib64
LDLIBS  = -lbitpack -l40locality -lcii40 -lm -O2

EXECS   =  um

all: $(EXECS)

# LINKING RULES:
um: instruction.o seg_mem.o um.o main.o
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# COMPILATION RULES:

instruction.o: instruction.c
	$(CC) $(CFLAGS) -c $< -o $@

um.o: um.c
	$(CC) $(CFLAGS) -c $< -o $@

seg_mem.o: seg_mem.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

# To get *any* .o file, compile its .c file with the following rule.
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(EXECS)  *.o 
