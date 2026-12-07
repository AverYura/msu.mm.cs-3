#pragma once

#include "../geometry/geometry.hpp" // points an distance
#include <algorithm>
#include <random>
#include <ratio>
#include <vector>
#include <chrono>



/* return */
struct KMeanResult {
		std::vector<int> labels; // кластер точки j points[j]
		std::vector<Point> centers; // центр кластера j 

		int iterations = 0; // число выполненных итераций
		double itertia = 0.0; // сумма квадратов расстояний
		double time = 0.0; // время выполнения

};
/* bool method отвечает за метод вычисления расстояний 0-def 1-square */
/* k - можно взять cones.size() , то есть число конусов */
KMeanResult kmean(std::vector<Point> &points, int k, bool method) {

		auto workinTimeStart = std::chrono::steady_clock::now();
		
		int n  =static_cast<int>(points.size()); // чило точек
		std::vector<Point> centers; // к-ты центров



		/* выбираем начальные центры k точек произвольно */
		std::vector<int> indicies; // индексы
		
		for (int i = 0; i < n; ++i) {
				indicies.push_back(i);
		}
		
		std::mt19937 gen(42); // генератор псевдо случайных чисел
		std::shuffle(indicies.begin(), indicies.end(), gen); // перемешиваем в нужном диапазоне
		
		for (int i = 0; i < k; ++i) {
			centers.push_back(points[indicies[i]]);
		}

		// Соотношение "точка - кластер"
		std::vector<int> labels(n, -1);

		int maxIterations = 300;
		int iterations = 0;
		double minDist, dist;

		for (int step = 0; step < maxIterations; ++step) {
				bool changed = false;

				/* ШАГ 3: распределение точек по центрам */

				for (int i = 0; i < n; ++i) {
						if (method) {
								minDist = distance_square(centers[0], points[i]);
						}else 
								minDist = distance(centers[0], points[i]);
						int nearest = 0;

						for (int j = 1; j < k; ++j) {
								if (method) {
										dist = distance_square(points[i], centers[j]);
								}else 
										dist = distance(points[i],centers[j]);
								if (dist < minDist) {
										minDist = dist;
										nearest = j;
								}
						}       

						// Проверяем, изменился ли кластер точки
						if (labels[i] != nearest) {
								changed = true;
								labels[i] = nearest;
						}
				}

				++iterations;

				// Если метки не изменились, алгоритм сошёлся

				if (!changed) {
						break;
				}

				/* ШАГ 4: пересчёт центров масс кластеров */

				std::vector<double> sumX(k, 0.0);
				std::vector<double> sumY(k, 0.0);
				std::vector<int> counte(k, 0);

				for (int i = 0; i < n; ++i) {

						int j = labels[i];

						sumX[j] += points[i].getX();
						sumY[j] += points[i].getY();
						counte[j] += 1;
				}

				for (int j = 0; j < k; ++j) {
						int m = counte[j];
						if (m > 0) {
								centers[j].setX(sumX[j] / m);
								centers[j].setY(sumY[j] / m);
						 }
				}
		}
		double inertia = 0.0; // функционал (инерция / wcss )
		//double x;

		for (int i = 0; i < n; ++i) {
				inertia += distance_square(points[i], centers[labels[i]]);		
				/*if (method) {
						x = distance_square(points[i], centers[labels[i]]);
				} else
						x = distance(points[i], centers[labels[i]]);

				inertia+= x*x;*/
		}
		
		KMeanResult res;
		res.iterations = iterations;
		res.centers = centers;
		res.labels = labels;
		res.itertia = inertia;

		auto workinTimeFin = std::chrono::steady_clock::now();

		res.time = std::chrono::duration<double,std::milli> (workinTimeFin - workinTimeStart).count();
		return res;
				
}
								
        


