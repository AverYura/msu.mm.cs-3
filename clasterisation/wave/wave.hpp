#pragma once

#include "../grid/grid.hpp"
#include <vector>

class Wave {
		private:
				// adjacency[i] contains indices of points adjacent to points[i].
				std::vector<std::vector<int>> adjacency;
				std::vector<int> labels; // номера кластеров

		public:
				// Original interface: all-pairs search, retained for comparison.
				void buildAdjacency(const std::vector<Point>& points, double eps);

				// Grid-accelerated search. cellsize must be > 0.
				void buildAdjacency(const std::vector<Point>& points, double eps, double cellsize);

				void clusterize();
				const std::vector<int>& getLabel() const;
};
