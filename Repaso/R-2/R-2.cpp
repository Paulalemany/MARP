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

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

void resuelveCaso() {
	// leer los datos de la entrada
	int N, K;
	cin >> N >> K;

	vector<int> descansos;
	vector<int> beneficio;

	int d;
	for (int i = 0; i < N; i++) {
		cin >> d;
		descansos.push_back(d);
	}

	for (int i = 0; i < N; i++) {
		cin >> d;
		beneficio.push_back(d);
	}

	vector<int> dp(N + 1, 0);
	for (int i = 1; i <= N; ++i) {
		int maxim = 0;
		for (int k = i + 1; k <= N; k++) {
			if (descansos[k] - descansos[i] >= K)	//El puesto es factible
				maxim = max(dp[i - 1], dp[k] + beneficio[k]);
		}
		dp[i] = maxim;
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
