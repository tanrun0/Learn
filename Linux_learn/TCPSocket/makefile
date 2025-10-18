ALL:client server
server:server.cpp
	g++ -o $@ $^ -std=c++17
client:client.cpp
	g++ -o $@ $^ -std=c++17
.PHONY:clean
clean:
	rm -f server client