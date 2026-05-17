#include "Grafo.h"
#include <iomanip>
#include <algorithm>
#include <cctype>

int verificarNombreCiudad(std::string, Ciudad*[], int);

Grafo::Grafo() {
    cantidadNodos = 0;
    //Inicializamos la matriz vacia
    for (int i = 0; i < MAX_NODOS; i++) {
        ciudades[i] = nullptr;
        for (int j = 0; j < MAX_NODOS; j++) {
            if (i == j) {
                matriz[i][j] = 0; // Distancia a sí mismo es 0
            }
            else {
                matriz[i][j] = INFINITO; // El resto arranca sin conexión
            }
        }
    }
}

int Grafo::obtenerIdCiudad() {
    for (int i = 0; i < MAX_NODOS; i++) {
        if (ciudades[i] == nullptr) {
            return i;
        }
	}
    return -1;
}

static std::string aMinusculas(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) { return std::tolower(c); });
	return s;
}   

bool Grafo::nombreYaExiste(const std::string& nombre) {
    std::string nombreMinusculas = aMinusculas(nombre);
    for (int i = 0; i < MAX_NODOS; i++) {
        if (ciudades[i] !=nullptr && aMinusculas(ciudades[i]->getNombre()) == nombreMinusculas) {
            return true;
        }
    }
    return false;
}

bool Grafo::coordenadasYaExisten(int x, int y) {
    for (int i = 0; i < MAX_NODOS; i++) {
		if (ciudades[i] != nullptr &&
            ciudades[i]->getX() == x && 
            ciudades[i]->getY() == y) {
            return true;
        }
    }
    return false;
}

bool Grafo::agregarCiudad(Ciudad* nuevaCiudad) {

    //verificamos si ya existe la ciudad ingresada
    if(nombreYaExiste(nuevaCiudad->getNombre())) {
        std::cout << "Error: Ya existe una ciudad llamada '" << nuevaCiudad->getNombre() << "'.\n";
        return false;
	}

    //verificamos que no exista otra ciudad con las mismas coordenadas
    if (coordenadasYaExisten(nuevaCiudad->getX(), nuevaCiudad->getY())) {
        std::cout << "Error: Ya existe una ciudad en las coordenadas (" << nuevaCiudad->getX() << ", " << nuevaCiudad->getY() << ").\n";
        return false;
    }

	//asignamos id libre    
    int idLibre = obtenerIdCiudad();
    if(idLibre==-1){
        std::cout << "Error: No se pueden agregar más ciudades, capacidad máxima alcanzada.\n";
        return false;
    }

	//asignamos el id y regisramos la ciudad en el grafo
	nuevaCiudad->setId(idLibre);
	ciudades[idLibre] = nuevaCiudad;
	cantidadNodos++;
    return true;
}

void Grafo::conectarRuta(int idOrigen, int idDestino, int distancia) {
    matriz[idOrigen][idDestino] = distancia;
    matriz[idDestino][idOrigen] = distancia;
}

void Grafo::cortarRuta(int idOrigen, int idDestino) {
    matriz[idOrigen][idDestino] = INFINITO;
    matriz[idDestino][idOrigen] = INFINITO;
}

void Grafo::imprimirMatriz() {
    std::cout << "\nMatriz de Adyacencia Logistica:\n";

    // 1. Imprimir los nombres de las ciudades arriba (Cabecera de columnas)
    std::cout << std::setw(20) << " ";
    for (int i = 0; i < cantidadNodos; i++) {
        // Imprimimos el nombre de la ciudad con un ancho fijo para que quede alineado
        std::cout << std::setw(18) << ciudades[i]->getNombre();
    }
    std::cout << "\n";

    // 2. Imprimir las filas con sus nombres y datos
    for (int i = 0; i < cantidadNodos; i++) {
        // Imprimir el nombre de la ciudad a la izquierda (Cabecera de fila)
        std::cout << std::setw(20) << ciudades[i]->getNombre();

        // Imprimir las distancias o el estado de la ruta
        for (int j = 0; j < cantidadNodos; j++) {
            if (matriz[i][j] == INFINITO) {
                std::cout << std::setw(18) << "INF";
            }
            else {
                std::cout << std::setw(18) << matriz[i][j];
            }
        }
        std::cout << "\n";
    }
}
