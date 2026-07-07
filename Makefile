CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra

router: main.cpp utils.cpp ethernet.cpp ipv4.cpp
	$(CXX) $(CXXFLAGS) main.cpp router.cpp utils.cpp ethernet.cpp ipv4.cpp -o router

clean:
	rm -f router