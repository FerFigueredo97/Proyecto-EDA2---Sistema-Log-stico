#include "AltaBaja.h"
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
   Función principal de la opción 2.
   ------------------------------------------------------------- */
void gestionarRuta(Grafo& grafo) {
    cout << "\n=== MODIFICAR ESTADO DE RUTA ===\n";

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

    bool estaActiva = grafo.rutaActiva(idOrigen, idDestino);

    //Chequea si la ruta esta activa o no y consulta si desea cambiar el estado
    if (estaActiva) {
        cout << "La ruta está habilitada.\n";
        cout << "¿Desea CORTAR esta ruta? (s/n): ";
    }
    else {
        cout << "La ruta está cortada.\n";
        cout << "¿Desea HABILITAR esta ruta? (s/n): ";
    }

    char respuesta;
    cin >> respuesta;
    limpiarEntrada();

    if (respuesta == 's' || respuesta == 'S') {
        if (estaActiva) {
            grafo.cortarRuta(idOrigen, idDestino);
            cout << "Ruta cortada exitosamente.\n";
        }
        else {
            grafo.habilitarRuta(idOrigen, idDestino);
            cout << "Ruta habilitada exitosamente.\n";
        }
    }
    else {
        cout << "Operación cancelada.\n";
    }

}