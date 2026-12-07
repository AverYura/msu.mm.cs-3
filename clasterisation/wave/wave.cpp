#include "wave.hpp"

#include <cmath>
#include <map>
#include <queue>
#include <stdexcept>

// Original version: useful as a reference for correctness and speed comparisons.
void Wave::buildAdjacency(const std::vector<Point>& points, double eps) {
    if (!std::isfinite(eps) || eps < 0.0) {
        throw std::invalid_argument("eps must be finite and nonnegative");
    }

    const int n = static_cast<int>(points.size());
    adjacency.assign(n, {});
    labels.clear();

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (distance(points[i], points[j]) <= eps) {
                adjacency[i].push_back(j);
                adjacency[j].push_back(i);
            }
        }
    }
}

// Optimized version: only compare points from cells that can be within eps.
void Wave::buildAdjacency(const std::vector<Point>& points,
                          double eps, double cellsize) {
    if (!std::isfinite(eps) || eps < 0.0 ||
        !std::isfinite(cellsize) || cellsize <= 0.0) {
        throw std::invalid_argument("invalid eps or cellsize");
    }

    const int n = static_cast<int>(points.size());
    adjacency.assign(n, {});
    labels.clear();

    // Keep indices, not copies of Points, so labels correspond to points[i].
    std::map<CellCoord, std::vector<int>> cells;
    for (int i = 0; i < n; ++i) {
        cells[getCell(points[i], cellsize)].push_back(i);
    }

    const int reach = static_cast<int>(std::ceil(eps / cellsize));

    for (int i = 0; i < n; ++i) {
        const CellCoord cell = getCell(points[i], cellsize);

        for (int di = -reach; di <= reach; ++di) {
            for (int dj = -reach; dj <= reach; ++dj) {
                const CellCoord neighbor{cell.i + di, cell.j + dj};
                auto it = cells.find(neighbor);
                if (it == cells.end()) {
                    continue;
                }

                for (int j : it->second) {
                    // Each undirected edge is added exactly once.
                    if (j <= i) {
                        continue;
                    }
                    if (distance(points[i], points[j]) <= eps) {
                        adjacency[i].push_back(j);
                        adjacency[j].push_back(i);
                    }
                }
            }
        }
    }
}

void Wave::clusterize() {
    const int n = static_cast<int>(adjacency.size());
    labels.assign(n, -1);
    int clusterId = 0;
    std::queue<int> q;

    for (int i = 0; i < n; ++i) {
        if (labels[i] != -1) {
            continue;
        }

        labels[i] = clusterId;
        q.push(i);

        while (!q.empty()) {
            const int current = q.front();
            q.pop();

            for (int neighbor : adjacency[current]) {
                if (labels[neighbor] == -1) {
                    labels[neighbor] = clusterId;
                    q.push(neighbor);
                }
            }
        }
        ++clusterId;
    }
}

const std::vector<int>& Wave::getLabel() const {
    return labels;
}
