CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
LIB      = marching_cubes_windows_mingw_x64.a
TARGET   = solution.exe
SRCS     = main.cpp sdf.cpp mesh.cpp serializer.cpp
OBJS     = $(SRCS:.cpp=.o)
HDRS     = sdf.hpp mesh.hpp serializer.hpp

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET) $(LIB)

%.o: %.cpp $(HDRS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	del /f $(OBJS) $(TARGET) *.glb

.PHONY: run clean