libmyc.a: mystdio.o mystring.o
	ar -rc -o $@ $^
%.o:%.c
	gcc -c $<
.PHONY:clean
clean:
	rm -rf *.a *.o

