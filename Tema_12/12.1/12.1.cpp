/*@ <authors>
 *
 * Nombre, apellidos y usuario del juez (TAISXXX) de los autores de la solución.
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>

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

int const INF = 1000000000;

int minEsfuerzo(vector<int> const& tablon) 
{
	int n = tablon.size() - 1;
	Matriz<int> cortes(n + 1, n + 1, 0); 
	
	for (int d = 2; d <= n; ++d)  // recorre diagonales 
		for (int i = 0; i + d <= n; ++i) { // recorre elementos de diagonal 
			int j = i + d; 
			cortes[i][j] = INF; 
			for (int k = i + 1; k < j; ++k) {
				int temp = cortes[i][k] + cortes[k][j] + 2 * (tablon[j] - tablon[i]);
				if (temp < cortes[i][j]) { // es mejor partir por k 
					cortes[i][j] = temp; 
				} 
			} 
		} 
	return cortes[0][n]; 
}

void resuelveCaso() {
	// leer los datos de la entrada
	int L, N;
	cin >> L >> N;
	vector<int> tablon;
	tablon.push_back(0);	//Quiero poner los límites del tablon también

	int c;
	for (int i = 0; i < N; i++) {
		cin >> c;
		tablon.push_back(c);
	}

	tablon.push_back(L);

	// resolver el caso posiblemente llamando a otras funciones
	cout << minEsfuerzo(tablon) << '\n';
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
