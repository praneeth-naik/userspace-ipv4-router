CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra


SRC = \
	main.cpp \
	router.cpp \
	utils.cpp \
	ethernet.cpp \
	ipv4.cpp \
	printer.cpp \
	routing_table.cpp

TARGET = router

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)