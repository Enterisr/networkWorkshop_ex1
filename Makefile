CXX := g++
CXXFLAGS := -std=c++17 -O2

all: server client

server: server.cpp common.h
	$(CXX) $(CXXFLAGS) -o $@ server.cpp

client: client.cpp common.h
	$(CXX) $(CXXFLAGS) -o $@ client.cpp

clean:
	rm -f server client

.PHONY: all clean
