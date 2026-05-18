#include "Grafo.h"
#include "Ciudad.h"
#include <iomanip>
#include <algorithm>
#include <vector>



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

void Grafo::agregarCiudad(Ciudad* nuevaCiudad) {
    if (cantidadNodos < MAX_NODOS) { 
		/*if (verificarNombreCiudad(nuevaCiudad->getNombre(), ciudades, cantidadNodos) != -1) {
			std::cout << "Error: El nombre de la ciudad '" << nuevaCiudad->getNombre() << "' ya existe en el grafo. No se puede agregar.\n";
			return;
		}*/
        int idLibre = obtenerIdCiudad();
        nuevaCiudad->setId(idLibre);
        ciudades[idLibre] = nuevaCiudad;
        cantidadNodos++;
    }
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

std::vector<int> Grafo::calcularRutaMasCorta(int idOrigen, int idDestino) {
    // 1. Utilizamos arreglos locales del tamaño MAX_NODOS para mantener la coherencia con tu código
    int distancias[MAX_NODOS];
    int previos[MAX_NODOS];
    bool visitados[MAX_NODOS];

    // 2. Inicializamos todos los nodos con valores por defecto
    for (int i = 0; i < MAX_NODOS; i++) {
        distancias[i] = INFINITO;
        previos[i] = -1; // -1 indicará que el nodo no tiene un nodo previo asignado
        visitados[i] = false;
    }

    // La distancia del nodo origen a sí mismo siempre es 0
    distancias[idOrigen] = 0;

    // 3. Evaluamos las ciudades registradas (hasta cantidadNodos)
    for (int i = 0; i < cantidadNodos - 1; i++) {
        int minDistancia = INFINITO;
        int u = -1;

        // Buscar el nodo no visitado con la distancia más corta registrada hasta el momento
        for (int j = 0; j < cantidadNodos; j++) {
            if (!visitados[j] && distancias[j] <= minDistancia) {
                minDistancia = distancias[j];
                u = j; // Guardamos el ID de la ciudad más cercana
            }
        }

        // Si el nodo más cercano es INFINITO o no hay más nodos alcanzables, terminamos
        if (u == -1 || distancias[u] == INFINITO) {
            break;
        }

        // Marcamos la ciudad como visitada para no volver a evaluarla
        visitados[u] = true;

        // 4. Actualizar las distancias de las ciudades adyacentes a 'u'
        for (int v = 0; v < cantidadNodos; v++) {
            // Verificamos que no esté visitado, que exista ruta y no sumemos infinito
            if (!visitados[v] && matriz[u][v] != INFINITO && distancias[u] != INFINITO) {
                int nuevaDistancia = distancias[u] + matriz[u][v];

                // Si la nueva suma es menor a la distancia conocida, actualizamos
                if (nuevaDistancia < distancias[v]) {
                    distancias[v] = nuevaDistancia;
                    previos[v] = u; // Registramos de dónde vinimos para armar la ruta
                }
            }
        }
    }

    // 5. Reconstrucción del camino final desde el Destino hacia el Origen
    std::vector<int> camino;
    for (int at = idDestino; at != -1; at = previos[at]) {
        camino.push_back(at);
    }

    // Invertimos el vector porque el camino se armó de atrás hacia adelante
    std::reverse(camino.begin(), camino.end());

    // 6. Validación final por si el destino era inalcanzable (rutas cortadas)
    if (camino.empty() || camino[0] != idOrigen) {
        return {}; // Retornamos un vector vacío si no hay solución
    }

    return camino;
}