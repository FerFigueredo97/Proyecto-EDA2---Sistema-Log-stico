#include "Grafo.h"
#include "Ciudad.h"
#include <iomanip>
#include <algorithm>
#include <vector>

using namespace std;

Grafo::Grafo() {
    cantidadNodos = 0;

    // 1. Le damos tamaño a la matriz dinámica en base a MAX_NODOS
    matriz.resize(MAX_NODOS, ::vector<Ruta>(MAX_NODOS));

    // 2. Llenamos la matriz vacía, accediendo con el punto (.)
    for (int i = 0; i < MAX_NODOS; i++) {
        ciudades[i] = nullptr;
        for (int j = 0; j < MAX_NODOS; j++) {
            if (i == j) {
                matriz[i][j].distancia = 0; // Distancia a sí mismo es 0
            }
            else {
                matriz[i][j].distancia = INFINITO; // El resto arranca sin conexión
            }
            // Agregamos los datos del objeto por defecto
            matriz[i][j].nombre = "Sin ruta";
            matriz[i][j].activa = false;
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
			::cout << "Error: El nombre de la ciudad '" << nuevaCiudad->getNombre() << "' ya existe en el grafo. No se puede agregar.\n";
			return;
		}*/
        int idLibre = obtenerIdCiudad();
        nuevaCiudad->setId(idLibre);
        ciudades[idLibre] = nuevaCiudad;
        cantidadNodos++;
    }
}

void Grafo::conectarRuta(int idOrigen, int idDestino, int distancia, string nombreRuta) {
    // Guardamos distancia, nombre y marcamos como activa (Ida)
    matriz[idOrigen][idDestino].distancia = distancia;
    matriz[idOrigen][idDestino].nombre = nombreRuta;
    matriz[idOrigen][idDestino].activa = true;

    // Repetimos para la vuelta (Vuelta)
    matriz[idDestino][idOrigen].distancia = distancia;
    matriz[idDestino][idOrigen].nombre = nombreRuta;
    matriz[idDestino][idOrigen].activa = true;
}
void Grafo::cortarRuta(int idOrigen, int idDestino) {
    // Ante una contingencia la marcamos inactiva
    matriz[idOrigen][idDestino].activa = false;
    matriz[idDestino][idOrigen].activa = false;
}

void Grafo::habilitarRuta(int idOrigen, int idDestino) {
    matriz[idOrigen][idDestino].activa = true;
    matriz[idDestino][idOrigen].activa = true;
}

bool Grafo::rutaActiva(int idOrigen, int idDestino) const {
    return matriz[idOrigen][idDestino].activa;
}

void Grafo::imprimirMatriz() {
    cout << "\nMatriz de Adyacencia Logistica:\n";

    // 1. Imprimir los nombres de las ciudades arriba (Cabecera de columnas)
    cout << setw(20) << " ";
    for (int i = 0; i < cantidadNodos; i++) {
        // Imprimimos el nombre de la ciudad con un ancho fijo para que quede alineado
        cout << setw(18) << ciudades[i]->getNombre();
    }
    cout << "\n";

    // 2. Imprimir las filas con sus nombres y datos
    for (int i = 0; i < cantidadNodos; i++) {
        // Imprimir el nombre de la ciudad a la izquierda (Cabecera de fila)
        cout << setw(20) << ciudades[i]->getNombre();

        // Imprimir las distancias o el estado de la ruta
        for (int j = 0; j < cantidadNodos; j++) {
            if (matriz[i][j].distancia == INFINITO) {
                cout << setw(18) << "INF";
            }
            else {
                cout << setw(18) << matriz[i][j].distancia;
            }
        }
        cout << "\n";
    }
}

vector<int> Grafo::calcularRutaMasCorta(int idOrigen, int idDestino) {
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
            if (!visitados[v] && matriz[u][v].distancia != INFINITO && distancias[u] != INFINITO &&
                matriz[u][v].activa == true) {
                int nuevaDistancia = distancias[u] + matriz[u][v].distancia;

                // Si la nueva suma es menor a la distancia conocida, actualizamos
                if (nuevaDistancia < distancias[v]) {
                    distancias[v] = nuevaDistancia;
                    previos[v] = u; // Registramos de dónde vinimos para armar la ruta
                }
            }
        }
    }

    // 5. Reconstrucción del camino final desde el Destino hacia el Origen
    vector<int> camino;
    for (int at = idDestino; at != -1; at = previos[at]) {
        camino.push_back(at);
    }

    // Invertimos el vector porque el camino se armó de atrás hacia adelante
    reverse(camino.begin(), camino.end());

    // 6. Validación final por si el destino era inalcanzable (rutas cortadas)
    if (camino.empty() || camino[0] != idOrigen) {
        return {}; // Retornamos un vector vacío si no hay solución
    }

    return camino;
}

void Grafo::imprimirCiudades() const {
    // 1. Cabecera informativa
    cout << "\nCiudades disponibles (ID - Nombre):\n";

    // 2. Recorremos el arreglo interno hasta la cantidad actual de nodos
    for (int i = 0; i < cantidadNodos; ++i) {
        if (ciudades[i] != nullptr) {
            cout << "  [" << i << "] " << ciudades[i]->getNombre() << '\n';
        }
    }
}

Ciudad* Grafo::obtenerCiudadPorId(int id) const {
    // Verificamos que el ID esté dentro de los límites y que haya una ciudad asignada.
    if (id >= 0 && id < MAX_NODOS && ciudades[id] != nullptr) {
        return ciudades[id];
    }
    return nullptr;  // ID inválido
}

int Grafo::obtenerDistancia(int idOrigen, int idDestino) const {
    if (idOrigen >= 0 && idOrigen < MAX_NODOS &&
        idDestino >= 0 && idDestino < MAX_NODOS) {
        return matriz[idOrigen][idDestino].distancia;
    }
    return INFINITO;   // Por seguridad devolvemos INFINITO si los índices son malos.
}

std::string Grafo::obtenerNombreRuta(int idOrigen, int idDestino) const {
    if (idOrigen >= 0 && idOrigen < MAX_NODOS &&
        idDestino >= 0 && idDestino < MAX_NODOS) {
        return matriz[idOrigen][idDestino].nombre;
    }
    return "Sin ruta";
}