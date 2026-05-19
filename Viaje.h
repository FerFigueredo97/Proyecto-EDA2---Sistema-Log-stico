#pragma once
#ifndef VIAJE_H
#define VIAJE_H

#include "Grafo.h"

/// Inicia el proceso de “viaje”:
/// 1) muestra ciudades, 2) pide origen y destino, 3) calcula ruta más corta,
///    4) la muestra por pantalla con nombres de rutas y distancia total.
void iniciarViaje(Grafo& grafo);

#endif // VIAJE_H
