#include "Viaje.h"
#include <iostream>
#include <limits>   // std::numeric_limits
#include <iomanip>  // std::setw para imprimir

using namespace std;

/* -------------------------------------------------------------
   Helper: Limpia el flujo de entrada después de un intento fallido.
   ------------------------------------------------------------- */
static void limpiarEntrada() {
    cin.clear();   // elimina el flag de error
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // descarta hasta el final de línea
}

/* -------------------------------------------------------------
   Función principal de la opción 1.
   ------------------------------------------------------------- */
void iniciarViaje(Grafo& grafo) {
    cout << "\n=== INICIAR VIAJE ===\n";

    // -----------------------------------------------------------------
    // 1) Listamos todas las ciudades disponibles (ID - Nombre)
    // -----------------------------------------------------------------
    grafo.imprimirCiudades();

    // -----------------------------------------------------------------
    // 2) Pedimos al usuario el ID de origen y de destino, validando.
    // -----------------------------------------------------------------
    int idOrigen = -1, idDestino = -1;

    // ---------- ORIGEN ----------
    while (true) {
        cout << "Ingrese el ID de la ciudad de ORIGEN: ";
        if (cin >> idOrigen && grafo.obtenerCiudadPorId(idOrigen) != nullptr) {
            break; // ID válido
        }
        cout << "ID inválido. Intente nuevamente.\n";
        limpiarEntrada();
    }

    // ---------- DESTINO ----------
    while (true) {
        cout << "Ingrese el ID de la ciudad de DESTINO: ";
        if (cin >> idDestino && grafo.obtenerCiudadPorId(idDestino) != nullptr) {
            if (idDestino == idOrigen) {
                cout << "El destino no puede ser igual al origen. Elija otro.\n";
                continue;
            }
            break; // ID válido
        }
        cout << "ID inválido. Intente nuevamente.\n";
        limpiarEntrada();
    }

    // Limpiamos cualquier salto de línea que haya quedado.
    limpiarEntrada();

    // -----------------------------------------------------------------
    // 3) Calculamos la ruta más corta usando Dijkstra (método ya existente).
    // -----------------------------------------------------------------
    vector<int> camino = grafo.calcularRutaMasCorta(idOrigen, idDestino);

    if (camino.empty()) {
        cout << "\nNo existe ruta entre la ciudad de origen y la de destino "
            "(puede que haya rutas cortadas).\n";
        return;
    }

    // -----------------------------------------------------------------
    // 4) Mostramos la ruta paso a paso y acumulamos la distancia total.
    // -----------------------------------------------------------------
    cout << "\nRuta mas corta encontrada:\n";
    int distanciaTotal = 0;

    for (size_t i = 0; i < camino.size(); ++i) {
        int idActual = camino[i];
        Ciudad* ciudadActual = grafo.obtenerCiudadPorId(idActual);

        // Mostramos el nombre de la ciudad actual.
        cout << setw(30) << left << ciudadActual->getNombre();

        // Si no es la última ciudad, imprimimos la información de la arista que la sigue.
        if (i + 1 < camino.size()) {
            int idSiguiente = camino[i + 1];
            int distancia = grafo.obtenerDistancia(idActual, idSiguiente);
            string nombreRuta = grafo.obtenerNombreRuta(idActual, idSiguiente);

            distanciaTotal += distancia;

            // Formato: --(RN 7, 91 km)-->
            cout << " --(" << nombreRuta << ", " << distancia << " km)--> ";
        }
    }
    cout << "\n\nDistancia total del recorrido: " << distanciaTotal << " km\n";
}
