CC=gcc
SRC=$(shell ls *.c)
OBJ=$(SRC:.c=.o)
TARGET=progressbar
RM=rm -f
$(TARGET):$(OBJ)
	@$(CC) $^ -o $@
%.o:%.c
	@$(CC) -c $< -o $@
.PHONY:clean
clean:
	$(RM) $(OBJ) $(TARGET)

