#include "gaussian.hpp"

/* генерация облака точек по гауссу */
/* опять таки мы подразумеваем, что введеное -1<rho<1 */
std::vector<Point> generateGaussian(const Cone& cone, int n, std::mt19937& gen, double rho) {
		double x, y;
		std::vector<Point> points;
		double sigma = cone.getRadius() / (1.0 + cone.getHeight());
		
		std::normal_distribution<double> normal(0.0,1.0);

		points.reserve(n>0 ? n :0); // выделяем память


		
		for(int i = 0; i < n; ++i){
				double z1 = normal(gen);
				double z2 = normal(gen);

				x = cone.getX() + sigma * z1;
				y = cone.getY() + sigma * (rho*z1 + std::sqrt(1.0 - rho*rho)*z2);
				points.emplace_back(x,y);
		}


		return points;
}

void fillGrid(const std::list<Cone>& cones, std::map<CellCoord, std::vector<Point>>& grid, int n, double cellsize, std::mt19937& gen, double rho){
		for (const Cone& cone : cones) {
				auto points = generateGaussian(cone, n, gen, rho);
				for (const Point& p : points) {
						addPoint(grid, p, cellsize);
				
				}
		}
}


