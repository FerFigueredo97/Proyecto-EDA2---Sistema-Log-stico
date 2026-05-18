#include "Ciudad.h"
#include <algorithm>
#include <cctype>

//int verificarNombreCiudad(std::string, Ciudad* [], int);

Ciudad::Ciudad(std::string p_nombre, int p_x, int p_y) {
	id = -1; // El ID se asignará posteriormente al agregar la ciudad al grafo, basado en su posición en el arreglo.
    nombre = p_nombre;
    x = p_x;
    y = p_y;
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
void Ciudad::setId(int p_id) {
    id = p_id;
}

//Función para verificar si el nombre de la ciudad ya existe en el grafo, evita clones de ciudades con el mismo nombre (aunque con diferente ID).
/*int verificarNombreCiudad(std::string nuevaCiudadNombre, Ciudad* ciudades[], int cantidadNodos) {

    std::transform(nuevaCiudadNombre.begin(), nuevaCiudadNombre.end(), nuevaCiudadNombre.begin(),
        [](unsigned char c) { return std::tolower(c); });

    for (int i = 0; i < cantidadNodos; i++) {
        std::string nombreExistente = ciudades[i]->getNombre();
        std::transform(nombreExistente.begin(), nombreExistente.end(), nombreExistente.begin(),
            [](unsigned char c) { return std::tolower(c); });

        if (nuevaCiudadNombre == nombreExistente) {
            return i;
        }
    }
    return -1;
}*/