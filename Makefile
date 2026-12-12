COMPILER := gcc
FLAGS := -Wall -g -Wextra 

EXEC = exec.e


PGMIO_LIB = $(patsubst include/%.h, lib/lib%.a, include/pgmio.h)
PGMIO_OBJS = $(patsubst src/%.c, bin/%.o, $(PGMIO_SRCS))
PGMIO_SRCS = $(wildcard src/pgmio/*.c)
PGMIO_BIN_DIR = bin/pgmio

LIB_DIR = lib

DEPENDENCIES = $(PGMIO_LIB)  


all : $(EXEC)

$(EXEC) : $(DEPENDENCIES) 
	$(COMPILER) main.c $(DEPENDENCIES) -o $@  


$(PGMIO_LIB) : $(PGMIO_OBJS) | $(LIB_DIR) 
	ar rcs $@ $^


bin/pgmio/%.o : src/pgmio/%.c | $(PGMIO_BIN_DIR)
	gcc $(FLAGS) -c $< -o $@


$(LIB_DIR) :
	mkdir -p $@

$(PGMIO_BIN_DIR) :
	mkdir -p $@

clean : 
	rm -r bin lib

.PHONY : clean
