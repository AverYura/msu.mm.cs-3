#include "stdio.h"

#include <cstddef>
#include <ctime>
#include <fstream> // работа с файлами 
#include <iostream> // инпут оутпут

#include <string> // работа со string
#include <chrono> // время работы
#include <variant>
#include <vector>

#include "control.hpp"

void checkin() {
		Control control;

		std::string command; // строковые команды
		std::string fileupload = "\nfirstly, you need to upload a file, type upload or help!\n\n";

		std::ifstream hfile("help.txt");
		std::ofstream logfile("log.txt");
		std::string line;

		auto workinTimeStart = std::chrono::steady_clock::now(); //время работы сеанса

		std::cout << "\nHello! Clasterisation programm is workin now, for FAQ type: help!\n\n";
		
		double time;
		bool flag = false; // файл загружен успешно

		while(true) {
				
				if(!std::getline(std::cin, command)) {
						break;
				}
				logfile << command << '\n';

				if (command == "stop!")	{
						auto workinTimeFin = std::chrono::steady_clock::now();
						double workinTime = std::chrono::duration<double, std::milli> (workinTimeFin - workinTimeStart).count();
						std::cout << "\nВРЕМЯ СЕАНСА:" << workinTime << "ms\n";
						break;
				}

				if (command == "help!"){
						hfile.clear(); // сброс eof
						hfile.seekg(0,std::ios::beg); // возврат в начало файла
						while(std::getline(hfile, line)) {
								std::cout << line << '\n';
						}
				}

				if (command == "upload") {

						std::cout << "\ntype file's name as filename.txt " << '\n';


						std::getline(std::cin, command);

						logfile << command << '\n';
						std::ifstream uploadF(command);
						if ((!uploadF.is_open()) || (uploadF.peek() == EOF)){
								std::cerr << "\nCannot open the file\n or the file is empty =( \n";
						} else {
								std::cout << "\nFile is succesfully uploaded!\n";
								flag = true;
								control.LoadFile(command);
								control.GenerateG();

						}
				}

				if (command == "kmean") {
								if (flag) {
										auto Z = control.Kmean();
										double x_def = Z[0];
										double x_sq = Z[1];
										std::cout << "\nвремя обычного k-mean: " << x_def <<" ms\n";
										std::cout << "\nвремя квадратичного k-mean: " << x_sq<<" ms\n";



								}else
								std::cout << fileupload << '\n';
				}

				if (command == "mst") {
						if (flag) {
								std::cout << "\n1)обычный или 2)сеточный (с клеточным разбиением)? Type 1 or 2:\n";
								std::getline(std::cin, command);
								logfile << command << '\n';
								if (command == "1") {
										auto [edges,length,time] = control.minST_1();
										std::cout << "\n Kruskal-1:\nEdges: " << edges << "\nLength: " << length << "\nTime: " << time << '\n';
								} else {
										if (command == "2") {
												auto [edges,length,time] = control.minST_2();
												std::cout << "\n Kruskal-2:\nEdges: " << edges << "\nLength: " << length << "\nTime: " << time << '\n';
										}else {
												std::cout << "\nтакой реализации нет! =( \n";
										}
								}
						} else {
								std::cout << fileupload << '\n';
						}
				}
				if (command == "wave") {
						if (flag) {
								std::cout << "\n1)обычный или 2)сеточный (с клеточным разбиением)? Type 1 or 2:\n";
								std::getline(std::cin, command);
								logfile << command << '\n';
								if (command == "1") {
										time = control.WaveAlg1();
										std::cout << "\nВремя работы Wave: " << time << "ms\n";
								}else { if (command == "2") {
										time = control.WaveAlg2();
										std::cout << "\nВремя работы Wave(с клеточным разб): " << time << "ms\n"; 
								}else { std::cout << "\nтакой реализации нет! =(\n";}}
						} else {
								std::cout << fileupload << '\n';
						}
				}


		}
}
