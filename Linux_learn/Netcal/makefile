ALL:calclient calserver
calserver:calserver.cpp
	g++ -o $@ $^ -std=c++17 -ljsoncpp
calclient:calclient.cpp
	g++ -o $@ $^ -std=c++17 -ljsoncpp
.PHONY:clean
clean:
	rm -f calserver calclient