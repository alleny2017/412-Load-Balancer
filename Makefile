# Compiler
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Werror

# Target executable
TARGET = loadbalancer

# Object files
OBJS = main.o Request.o WebServer.o LoadBalancer.o Firewall.o

# Default target
all: $(TARGET)

# Link step
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile steps
main.o: main.cpp LoadBalancer.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Request.o: Request.cpp Request.h
	$(CXX) $(CXXFLAGS) -c Request.cpp

WebServer.o: WebServer.cpp WebServer.h Request.h
	$(CXX) $(CXXFLAGS) -c WebServer.cpp

LoadBalancer.o: LoadBalancer.cpp LoadBalancer.h WebServer.h Request.h Firewall.h
	$(CXX) $(CXXFLAGS) -c LoadBalancer.cpp

Firewall.o: Firewall.cpp Firewall.h
	$(CXX) $(CXXFLAGS) -c Firewall.cpp

# Clean target
clean:
	rm -f $(TARGET) *.o