CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra

router: main.cpp utils.cpp ethernet.cpp
	$(CXX) $(CXXFLAGS) main.cpp router.cpp utils.cpp ethernet.cpp -o router

clean:
	rm -f router