.PHONY:all
all:client.exe server.exe

client.exe:comm.cpp client.cpp
	g++ -o $@ $^
server.exe:comm.cpp server.cpp
	g++ -o $@ $^

.PHONY:clean
clean:
	rm -f *.exe
