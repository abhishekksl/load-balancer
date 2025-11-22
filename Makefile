CXX = g++
CXXFLAGS = -O2 -std=c++17

SRC = src/main.cpp
OUT = load_balancer

all: $(OUT)

$(OUT): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
