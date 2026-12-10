
/*@ <authors>
 *
 * Paula, Alemany Rodríguez (MARP01).
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <deque>
using namespace std;

#include "Digrafo.h"

/*@ <answer>

 Estamos ante un problema que se resuelve mediante un Digrafo y una Ordenación topológica
 Primero usamos el Digrafo para ver las dependencias entre recuerdos,
 los nodos (N) son las ciudades que ha visitado mientras que las aristas (M) es su memoria de 
 a cual ha ido antes de otra.

 Determinar que los recuerdos son plausibles es que exista una manera de haber ido a una ciudad
 tras otra sin haber ciclos. De ser así damos el orden posible.

 El coste en tiempo de la solución está en el orden de O(N + M) siendo N el numero de nodos 
 y M el numero de aristas. Por otro lado el coste en espacio es de O(N) por la cola para los vertices.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class OrdenTopologico {
public:
	// g es DAG
	OrdenTopologico(Digrafo const& g) : visit(g.V(), false), ant(g.V()),
										apilado(g.V(), false), hayciclo(false) {
		for (int v = 0; v < g.V(); ++v)
			if (!visit[v])
				dfs(g, v);
	}
	// devuelve la ordenación topológica
	std::deque<int> const& orden() const {
		return _orden;
	}
	bool hayCiclo() const { return hayciclo; }

private:

	std::vector<bool> visit;
	std::vector<int> ant; // ant[v] = vértice anterior en el camino a v
	std::vector<bool> apilado; // apilado[v] = ¿está el vértice v en la pila?
	std::deque<int> _orden; // ordenación topológica
	bool hayciclo;

	void dfs(Digrafo const& g, int v) {
		apilado[v] = true;
		visit[v] = true;
		for (int w : g.ady(v)) {
			if (hayciclo) // si hemos encontrado un ciclo terminamos
				return;

			if (!visit[w]) { // encontrado un nuevo vértice, seguimos
				ant[w] = v;
				dfs(g, w);
			}
			else if (apilado[w]) // hemos detectado un ciclo
				hayciclo = true;
		}
			
		_orden.push_front(v);
		apilado[v] = false;
	}
};

bool resuelveCaso() {
	// leer los datos de la entrada
	int N, M;
	cin >> N >> M;

	if (N == 0 && M == 0)
		return false;

	// resolver el caso posiblemente llamando a otras funciones
	Digrafo recuerdos(N);
	int a, b;
	for (int i = 0; i < M; i++) {
		cin >> a >> b;
		recuerdos.ponArista(a - 1, b - 1);
	}

	// escribir la solución
	OrdenTopologico o(recuerdos);

	if (!o.hayCiclo()) {
		cout << "SI ";
		for (auto r : o.orden())
			cout << r + 1 << " ";
	}
	else
		cout << "NO";

	cout << '\n';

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

	while (resuelveCaso());

	// para dejar todo como estaba al principio
#ifndef DOMJUDGE
	std::cin.rdbuf(cinbuf);
	std::cout << "Pulsa Intro para salir..." << std::flush;
	std::cin.get();
#endif
	return 0;
}
