/*@ <authors>
 *
 * Nombre, apellidos y usuario del juez (TAISXXX) de los autores de la solución.
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

#include "EnterosInf.h"
#include "Matriz.h"

/*@ <answer>

 monedas(i,j) = mínima cantidad de monedas hasta tipo i para pagar la cantidad exacta j

 _RECURSION_
 Siendo vi el valor de la moneda de tipo i y ci la cantidad de monedas de tipo i que tenemos

					monedas(i-1, j) vi > j
 monedas(i,j) =
					min(monedas(i-1, j-k*vi) + k) si K*vi <= j
					0 <= k <= ci
 _CASOS BASE_

 monedas(0,j) = INF -> Es imposible pagar la cantidad
 monedas(i,0) = 0	-> El minimo de monedas para pagar 0 son 0 monedas

 _LLAMADA INICIAL_

 monedas(n, C)

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

struct solucion {
	EntInf num;
	vector<int> usadas;
};

solucion devolver_cambio(vector<int> const& valores, vector<int> cantidades, int C)
{
	solucion sol;
	int n = valores.size();
	Matriz<EntInf> monedas(n + 1, C + 1, Infinito);

	monedas[0][0] = 0;

	for (int i = 1; i <= n; ++i)
	{
		monedas[i][0] = 0;
		for (int j = 1; j <= C; ++j)
			if (valores[i - 1] > j)
				monedas[i][j] = monedas[i - 1][j];
			else {

				EntInf minK = Infinito;
				for (int k = 0; k <= cantidades[i - 1]; k++) {
					if (k * valores[i - 1] <= j)
						minK = min(monedas[i - 1][j - k * valores[i - 1]] + k, minK);
				}

				monedas[i][j] = minK;
			}
	}
	sol.num = monedas[n][C];
	
	vector<int> usadas(n, 0);        // usadas[t] = cuántas monedas del tipo t se usan
	
	if (monedas[n][C] != Infinito) 
	{ 
		int j = C; 
		for (int i = n; i >= 1; --i)
		{
			for (int k = 0; k <= cantidades[i - 1] && k * valores[i - 1] <= j; k++) {
				if (monedas[i - 1][j - k * valores[i - 1]] != Infinito &&	//Si el precio anterior se puede pagar
					monedas[i - 1][j - k * valores[i - 1]] + k == monedas[i][j]) //Y el valor guardado coincide con esta cantidad
				{
					usadas[i - 1] = k;	//Hemos usado k monedas de este tipo
					j -= k * valores[i - 1];
					break;
				}

			}
		}
	} 

	sol.usadas = usadas;
	return sol;
}

void resuelveCaso() {
	// leer los datos de la entrada
	int N;	//Tipos de monedas que tenemos

	cin >> N;

	vector<int> valores;
	int dato;
	for (int i = 0; i < N; i++) {
		cin >> dato;
		valores.push_back(dato);
	}

	vector<int> cantidad;
	for (int i = 0; i < N; i++) {
		cin >> dato;
		cantidad.push_back(dato);
	}

	int C;	//Cantidad a pagar
	cin >> C;

	// resolver el caso posiblemente llamando a otras funciones
	solucion sol = devolver_cambio(valores, cantidad, C);

	if (sol.num != Infinito && sol.num > 0) {
		cout << "SI ";

		for (auto m : sol.usadas)
			cout << m << ' ';

		cout << '\n';
	}
	else
		cout << "NO " << '\n';

	// escribir la solución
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
