COMPILER := gcc
FLAGS := -Wall -g -Wextra 

EXE = exec.e


PGMIO_LIB = $(patsubst include/%.h, lib/lib%.a, include/pgmio.h)
PGMIO_OBJS = $(patsubst src/%.c, bin/%.o, $(PGMIO_SRCS))
PGMIO_SRCS = $(wildcard src/pgmio/*.c)
PGMIO_BIN_DIR = bin/pgmio

BTC_LIB = $(patsubst include/%.h, lib/lib%.a, include/btc.h)
BTC_OBJS = $(patsubst src/%.c, bin/%.o, $(BTC_SRCS))
BTC_SRCS = $(wildcard src/btc/*.c)
BTC_BIN_DIR = bin/btc

PGMDATA_LIB = $(patsubst include/%.h, lib/lib%.a, include/pgmdata.h)
PGMDATA_OBJS = $(patsubst src/%.c, bin/%.o, $(PGMDATA_SRCS))
PGMDATA_SRCS = $(wildcard src/pgmdata/*.c)
PGMDATA_BIN_DIR = bin/pgmdata

COMP_EXE = compressor.e
DCOMP_EXE = decompressor.e

LIB_DIR = lib

DEPENDENCIES = $(PGMIO_LIB) $(BTC_LIB) $(PGMDATA_LIB)  


compressor : $(COMP_EXE)

$(COMP_EXE) : $(DEPENDENCIES)
	$(CC) $(FLAGS) compressor.c $^ -o $@
	
decompressor : $(DCOMP_EXE)

$(DCOMP_EXE) : $(DEPENDENCIES)
	$(CC) $(FLAGS) decompressor.c $^ -o $@

$(PGMIO_LIB) : $(PGMIO_OBJS) | $(LIB_DIR) 
	@echo "[INFO] generating $@"
	@ar rcs $@ $^

bin/pgmio/%.o : src/pgmio/%.c | $(PGMIO_BIN_DIR)
	@echo "[INFO] compiling $@"
	@gcc $(FLAGS) -c $< -o $@

$(PGMIO_BIN_DIR) :
	@mkdir -p $@




$(BTC_LIB) : $(BTC_OBJS) | $(LIB_DIR) 
	@echo "[INFO] generating $@"
	@ar rcs $@ $^

bin/btc/%.o : src/btc/%.c | $(BTC_BIN_DIR)
	@echo "[INFO] compiling $@"
	@gcc $(FLAGS) -c $< -o $@

$(BTC_BIN_DIR) :
	@mkdir -p $@


$(PGMDATA_LIB) : $(PGMDATA_OBJS) | $(LIB_DIR) 
	@echo "[INFO] generating $@"
	@ar rcs $@ $^

bin/pgmdata/%.o : src/pgmdata/%.c | $(PGMDATA_BIN_DIR)
	@echo "[INFO] compiling $@"
	@gcc $(FLAGS) -c $< -o $@

$(PGMDATA_BIN_DIR) :
	@mkdir -p $@


$(LIB_DIR) :
	@mkdir -p $@


clean : 
	@rm -rf $(LIB_DIR) bin $(EXE) $(COMP_EXE) $(DCOMP_EXE) 

.PHONY : clean compressor decompressor
