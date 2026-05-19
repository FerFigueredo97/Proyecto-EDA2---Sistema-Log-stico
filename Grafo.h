#ifndef GRAFO_H
#define GRAFO_H
#include "Ciudad.h"
#include <iostream>
#include <vector>
#include <string>   // Necesario para el nombre de la ruta

#define MAX_NODOS 50
#define INFINITO 99999

using std::string;

// 1. Creamos el objeto Ruta (usamos un struct para facilitar el acceso a sus datos)
struct Ruta {
    int distancia = INFINITO;
    std::string nombre = "Sin Ruta";
    bool activa = false;
};

class Grafo {
private:
    Ciudad* ciudades[MAX_NODOS];
    int cantidadNodos;
    std::vector<std::vector<Ruta>> matriz;

public:
    Grafo();

    int obtenerIdCiudad();
    void agregarCiudad(Ciudad* nuevaCiudad);
    void conectarRuta(int idOrigen, int idDestino, int distancia, string nombreRuta);
    void cortarRuta(int idOrigen, int idDestino);
    void habilitarRuta(int idOrigen, int idDestino);
    bool rutaActiva(int idOrigen, int idDestino) const;
    void imprimirMatriz();
    std::vector<int> calcularRutaMasCorta(int origen, int destino);

    /// Imprime en consola los IDs y nombres de todas las ciudades registradas.
    void imprimirCiudades() const;

    /// Devuelve el puntero a la ciudad con el ID indicado (nullptr si no existe).
    Ciudad* obtenerCiudadPorId(int id) const;

    /// Devuelve la distancia almacenada en la matriz entre dos ciudades.
    int obtenerDistancia(int idOrigen, int idDestino) const;

    /// Devuelve el nombre de la ruta (ej. "RN 7") entre dos ciudades.
    std::string obtenerNombreRuta(int idOrigen, int idDestino) const;
};

#endif