#include "Acciones.h"	
#include <iostream>
#include <string>	
#include <limits>

void agregarCiudad(Grafo& grafo) {
	std::string nombre;
	int x, y;
	
	std::cout << "Ingrese el nombre de la nueva ciudad: ";
	std::getline(std::cin, nombre);

	if (nombre.empty()) {
		std::cout << "Error: El nombre de la ciudad no puede estar vacío.\n";
		return;
	}

	std::cout << "Coordenada X: ";
	while (!(std::cin >> x)) {
		std::cout << "Entrada no válida. Por favor ingrese un números enteros para la coordenada X: ";
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}

	std::cout << "Coordenada Y: ";
	while (!(std::cin >> y)) {
		std::cout << "Entrada no válida. Por favor ingrese un números enteros para la coordenada Y: ";
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}

	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Limpiar el buffer

	Ciudad* nuevaCiudad = new Ciudad(nombre, x, y);
	if (grafo.agregarCiudad(nuevaCiudad)) {
		std::cout << "Ciudad '" << nombre << "' agregada exitosamente.\n";
	}
	else {
		delete nuevaCiudad; // Liberar memoria si no se pudo agregar
	}
}