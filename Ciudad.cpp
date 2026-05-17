#include "Ciudad.h"

Ciudad::Ciudad(std::string p_nombre, int p_x, int p_y) {
    id = -1; 
    nombre = p_nombre;
    x = p_x;
    y = p_y;
    activa = true; // por defecto la ciudad arranca habilitada
}

int Ciudad::getId() {
    return id;
}

std::string Ciudad::getNombre() {
    return nombre;
}

int Ciudad::getX() {
    return x;
}

int Ciudad::getY() {
    return y;
}

bool Ciudad::estaActiva() {
    return activa;
}

void Ciudad::setId(int p_id) {
    id = p_id;
}  

void Ciudad::setActiva(bool estado) {
    activa = estado;
}