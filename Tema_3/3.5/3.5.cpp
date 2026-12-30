
/*@ <authors>
 *
 * Nombre, apellidos y usuario del juez (TAISXXX) de los autores de la solución.
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <unordered_map>

using namespace std;

#include "IndexPQ.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>

 Escribe aquí un comentario general sobre la solución, explicando cómo
 se resuelve el problema y cuál es el coste de la solución, en función
 del tamaño del problema.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct fruta {
	string nombre = "";
	int cantidad = 0;
};

bool operator<(fruta const& a, fruta const& b) {
	return b.cantidad < a.cantidad ||
		(b.cantidad == a.cantidad && a.nombre < b.nombre);
}

bool resuelveCaso() {
	// leer los datos de la entrada
	int N;
	cin >> N;

	unordered_map<string, pair<int,int>> stock;	//Nombre, {stock, cantidad vendida}
	unordered_map<string, int> frutas;
	IndexPQ<fruta> masVendida(N);
	IndexPQ<fruta> masAbundante(N);

	string fruta;
	int cantidad;
	for (int i = 0; i < N; i++) {
		cin >> fruta;
		cin >> cantidad;
		stock[fruta] = { cantidad, 0 };
		frutas[fruta] = i;

		masVendida.push(i, { fruta, 0 });
		masAbundante.push(i, { fruta, cantidad });
	}
	// resolver el caso posiblemente llamando a otras funciones

	int E;
	cin >> E;

	// escribir la solución
	char e;
	string nombre;
	int n;
	for (int i = 0; i < E; i++) {
		cin >> e;

		switch (e)
		{
		case 'C':
			cin >> nombre >> n;
			if (stock[nombre].first < n && stock[nombre].first > 0) {
				stock[nombre].second += stock[nombre].first;
				stock[nombre].first = 0;
			}
			else if (stock[nombre].first > 0){
				stock[nombre].second += n;
				stock[nombre].first -= n;
			}

			masVendida.update(frutas[nombre], { nombre, stock[nombre].second });
			masAbundante.update(frutas[nombre], { nombre, stock[nombre].first });
			break;

		case 'P':
			cin >> nombre >> n;
			stock[nombre].first += n;
			masAbundante.update(frutas[nombre], { nombre, stock[nombre].first });
			break;

		case 'Q':

			if (masAbundante.top().prioridad.cantidad <= 0)
				cout << "NO HAY; ";
			else
				cout << masAbundante.top().prioridad.nombre << " " << masAbundante.top().prioridad.cantidad << "; ";

			if (masVendida.top().prioridad.cantidad == 0)
				cout << "NO HAY\n";
			else
				cout << masVendida.top().prioridad.nombre << " " << masVendida.top().prioridad.cantidad << '\n';
			break;

		default:
			break;
		}
	}

	cout << "---\n";

	return true;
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
