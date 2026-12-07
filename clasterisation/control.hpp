#include "geometry/geometry.hpp"
#include "io/io.hpp"
#include "grid/grid.hpp"
#include "gaussian/gaussian.hpp"
#include "k-means/kmean.hpp"
#include "MST-realisations/mst.hpp"
#include "wave/wave.hpp"

#include <any>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <random>
#include <ratio>
#include <string>
#include <tuple>
#include <variant>
#include <vector>



struct Config {
		double cellsize;
		int points;
		int clusters; // для k-mean
		double eps; // порог
		double rho;

};

class Control {
		private:
				Config config;
				std::list<Cone> cones;
				std::map<CellCoord,std::vector<Point>> grid;
				std::vector<Point> points;
				KMeanResult result_def;	// k -средних
				std::vector<Edge> mst1, mst2;	// результаты работы алгоритма краскала 	
				Wave wave; // волна без сетки
				Wave wave_cell; // с сеткой
		public:
				// загрузка входного файла с конусами
				void LoadFile(const std::string& filename) {
						std::ofstream fout("txt/cone-points.txt");
						cones = Read(filename);
						for (const Cone& cone : cones) {
								writeConePoints(cone, fout);
								fout << "\n";
						}


				}
				
				//чтение конфига (возвращает структуру)
				Config ReadConfig(const std::string& filename) {
						Config conf;
						std::ifstream file(filename);
						std::string line, key, value, equal;
						
						/* чтение из файла строк вида smth = value */
						while (file >> key >> equal >> value) {
								if (key == "cellsize") {
										conf.cellsize = std::stod(value);
								}
								if (key == "points") {
										conf.points = std::stoi(value);
								}
								if (key == "clusters") {
										conf.clusters = std::stoi(value);
								}
								if (key == "eps") {
										conf.eps = std::stod(value);
								}
								if (key == "rho") {
										conf.rho = std::stod(value);
								}

						}
						return conf;
				}
				
				// генерация точек
				void GenerateG(){
						std::mt19937 gen(std::random_device{}());
						config = ReadConfig("conf.txt");
						grid.clear(); // очистка грида 

						fillGrid(cones, grid, config.points, config.cellsize, gen, config.rho);
						points = collectPoints(grid); // собираем точки из сетки в 1 вектор.

				}
				
				// 2 метода k-mean, возвращают время работы
				std::vector<double> Kmean() {
						result_def = kmean(points, config.clusters, false);
						KMeanResult result_sq = kmean(points, config.clusters, true);

						std::ofstream fout3("txt/kmeans-clusters.txt");
						WriteClusters(points, result_def.labels, fout3);

						std::ofstream foutcenters("txt/kmeans-centers.txt");
		
						/* запись координат центров клстеров k mean */
						for (const Point& p : result_def.centers) {
								foutcenters << p.getX() << " "
										<<p.getY() << '\n';
						}
						
				
						return {result_def.time, result_sq.time};
				}

				// 2 метода MST (с сеткой и без)

				std::tuple<size_t,double,double> minST_1() {
						mst1.clear();

						auto start = std::chrono::steady_clock::now();
						Kruskal_1 kruskal1;
						mst1 = kruskal1.builtMST(points);
						auto end = std::chrono::steady_clock::now();
						double time = std::chrono::duration<double, std::milli> (end - start).count();

						double length = 0.0;

						for (const Edge& e :mst1) {
								length += e.dist;
						}

						std::ofstream lengths1("txt/lengths-full.txt");
						writeEdgeLengths(mst1, lengths1);

						return {mst1.size(), length, time};
				}

				std::tuple<size_t,double,double> minST_2() {
						mst2.clear();

						auto start = std::chrono::steady_clock::now();
						Kruskal_2 kruskal2;
						mst2 = kruskal2.builtMST(points, config.cellsize);
						auto end = std::chrono::steady_clock::now();
						double time = std::chrono::duration<double, std::milli>(end - start).count();

						double length = 0.0;

						std::ofstream fout2("txt/mst-grid.txt");
						writeMST(points, mst2, fout2);


						for (const Edge& e : mst2) {
								length +=e.dist;
						}

						std::ofstream lengths2("txt/lengths-grid.txt");
						writeEdgeLengths(mst2, lengths2);

						return {mst2.size(), length, time};
				}

				double WaveAlg1() {
						auto start = std::chrono::steady_clock::now();
						wave.buildAdjacency(points, config.eps);
						wave.clusterize();
						auto end = std::chrono::steady_clock::now();
						double time = std::chrono::duration<double, std::milli>(end- start).count();

						std::ofstream clusterFile("txt/clusters.txt");
						WriteClusters(points, wave.getLabel(), clusterFile);
		
						// сюда заносим точки гауссового распределения
						std::ofstream gaussP("txt/gauss-points.txt");
		
						//сюда заносим координаты клеток
						std::ofstream cellP("txt/cell-points.txt");

						writeGrid(grid, config.cellsize, gaussP, cellP);

						return time;
				}

				double WaveAlg2() {
						auto start = std::chrono::steady_clock::now();
						wave_cell.buildAdjacency(points,config.eps,config.cellsize);
						wave_cell.clusterize();
						auto end = std::chrono::steady_clock::now();
						double time = std::chrono::duration<double, std::milli>(end - start).count();

						return time;
				}




						

						









};
