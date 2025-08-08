// clear ; g++ exemplo_cpp.cpp -o exemplo_cpp ; ./exemplo_cpp
#include <bits/stdc++.h>		//biblioteca que inclui a função stable_sort() para ordenar vetor. Pesquise a documentação.
#include <iostream>
#include <chrono>
#include <vector>
#include <mutex>
#include <thread>
#include <fstream>


std::mutex mutex;

void minhaThread(int parametro1, int* parametro2) {
	std::ofstream arquivo;
	mutex.lock();
	arquivo.open("arquivo_" + std::to_string(parametro1) + ".txt");
    std::cout << "Esta é a thread " << parametro1 << "." << std::endl;
	arquivo << "e grava texto no arquivo " << *parametro2 << std::endl;
	arquivo.close();
	mutex.unlock();
}

int main() {
	int qtdeThreads, *ponteiro = &qtdeThreads;
	std::vector<std::thread> threads;

	std::cout << "Digite quantas threads devem ser criadas (Digite 0 para sair):\n--> ";
	std::cin >> qtdeThreads;
	if (qtdeThreads == 0) {
		return 0;
	}
	const auto tempoInicioProcessamento = std::chrono::high_resolution_clock::now();
	threads.reserve(qtdeThreads);
	for (int cont = 0; cont < qtdeThreads; cont++){
		threads.emplace_back(minhaThread, cont, std::ref(ponteiro));
	}
	for (auto& thread: threads) {
		thread.join();
	}
	const auto tempoFimProcessamento = std::chrono::high_resolution_clock::now();
	const std::chrono::duration<double, std::milli> tempoDecorrido = tempoFimProcessamento - tempoInicioProcessamento;
	std::cout << "O tempo para abrir e esperar pela execução de todas as threads foi de " << tempoDecorrido.count() << " ms." << std::endl;
    return 0;
} 
