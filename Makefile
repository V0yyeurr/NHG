CC = tcc #replace with your C compiler
SRC = src/tokenizer.c

run:
	$(CC) $(SRC) -run
