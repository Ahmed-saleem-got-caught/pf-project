CXX      = g++
CXXFLAGS = -std=c++17 -Wall -O2
LIBS     = -lssl -lcrypto

all: server client

server: src/server.cpp
	$(CXX) $(CXXFLAGS) src/server.cpp -o server $(LIBS)

client: src/client.cpp
	$(CXX) $(CXXFLAGS) src/client.cpp -o client $(LIBS)

clean:
	rm -f server client
