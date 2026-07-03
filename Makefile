CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra

router: main.cpp utils.cpp
	$(CXX) $(CXXFLAGS) main.cpp utils.cpp -o router

clean:
	rm -f router