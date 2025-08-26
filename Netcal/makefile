ALL:client server
server:server.cpp
	g++ -o $@ $^ -std=c++17 -ljsoncpp
client:client.cpp
	g++ -o $@ $^ -std=c++17 -ljsoncpp
.PHONY:clean
clean:
	rm -f server client