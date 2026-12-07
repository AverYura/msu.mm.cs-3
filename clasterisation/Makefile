CXX = g++
CXXFLAGS = -DM=10 -O3 -mfpmath=sse -fstack-protector-all -g -W -Wall -Wextra -Wunused -Wcast-align -Werror -pedantic -pedantic-errors -Wfloat-equal -Wpointer-arith -Wformat-security -Wmissing-format-attribute -Wformat=1 -Wwrite-strings -Wcast-align -Wno-long-long -Woverloaded-virtual -Wnon-virtual-dtor -Wcast-qual -Wno-suggest-attribute=format

SRC = start.cpp control.hpp check.hpp geometry/geometry.cpp grid/grid.cpp gaussian/gaussian.cpp io/io.cpp k-means/kmean.hpp MST-realisations/mst.hpp wave/wave.cpp

program:
	$(CXX) $(CXXFLAGS) $(SRC) -o start

clean:
	rm -f start
