/*@ <authors>
 *
 * Nombre, apellidos y usuario del juez (TAISXXX) de los autores de la solución.
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

#include "Matriz.h"

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct fecha {
	int dia;
	int hora;
	int minutos;
};

istream& operator>>(istream& entrada, fecha& h) {
	char separador;   // para consumir el ':'
	entrada >> h.dia >> h.hora >> separador >> h.minutos;
	return entrada;
}

struct peli {
	int inicio;
	int duracion;
	int fin;
};

int toMins(fecha const a) {
	return a.dia * 1440 + a.hora * 60 + a.minutos;
}

void resuelveCaso() {
	// leer los datos de la entrada
	int N;
	cin >> N;
	vector<peli> pelis;
	vector<int> fines;

	fecha f;
	int d;
	for (int i = 0; i < N; i++) {
		cin >> f >> d;
		pelis.push_back({toMins(f), d, toMins(f) + d});
	}

	sort(pelis.begin(), pelis.end(),
		[](peli const& a, peli const& b) { return a.fin < b.fin; });
	for (auto const& p : pelis)
		fines.push_back(p.fin);

	vector<long long> dp(N + 1, 0);
	for (int i = 1; i <= N; ++i) {
		int k = upper_bound(fines.begin(), fines.end(), pelis[i - 1].inicio - 10) - fines.begin();
		dp[i] = max(dp[i - 1], dp[k] + pelis[i - 1].duracion);
	}
	cout << dp[N] << '\n';
}

//@ </answer>
//  Lo que se escriba dejado de esta línea ya no forma parte de la solución.

int main() {
	// ajustes para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
	std::ifstream in("casos.txt");
	if (!in.is_open())
		std::cout << "Error: no se ha podido abrir el archivo de entrada." << std::endl;
	auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

	int numCasos;
	std::cin >> numCasos;
	for (int i = 0; i < numCasos; ++i)
		resuelveCaso();

	// para dejar todo como estaba al principio y parar antes de salir
#ifndef DOMJUDGE
	std::cin.rdbuf(cinbuf);
	std::cout << "Pulsa Intro para salir..." << std::flush;
	std::cin.get();
#endif

	return 0;
}
