// pruebaOMP.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <omp.h>
#include <random>

#define N 1000
#define chunk 100
#define mostrar 10

void imprimeArreglo(float *d);

int main()
{
std::cout << "Verificando la instalacion de las directivas OMP!\n";

# ifdef _OPENMP
	std::cout << "OMP Disponible y funcionando" << _OPENMP << std::endl;
#endif

	std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<int> dist(0, 100);

	std::cout << "Sumando Arreglos en Pararelo\n";
	float a[N], b[N], c[N];
	int i;

	for (i = 0; i < N; i++)
	{
		a[i] = (float)dist(gen);
		b[i] = (float)dist(gen);

	}

	int pedazos = chunk;

	#pragma omp parallel for \
	shared(a,b,c,pedazos) private(i) \
	schedule(static, pedazos)

	for (i = 0; i < N; i++)
	{
		c[i] = a[i] + b[i];
	}

	std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
	imprimeArreglo(a);
	std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
	imprimeArreglo(b);
	std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c: " << std::endl;
	imprimeArreglo(c);
}

void imprimeArreglo(float *d)
{
	for (int x = 0; x < mostrar; x++)
	{
		std::cout << d[x] << " - ";
	}
	std::cout << std::endl;
}