#include <iostream>
#include "Grafo.h"
#include "Menu.h"
#include "Acciones.h"

int main() {
    Grafo redLogistica;

    // 1. CREAR LAS CIUDADES (Nodos)
    // se asigna id automaticamente al agregarlas al grafo
    // (Las coordenadas X e Y son inventadas por ahora, se ajustarán cuando pongamos el TImage).
    Ciudad* mendoza = new Ciudad("Mendoza Capital", 100, 100);
    Ciudad* lasCatitas = new Ciudad("Las Catitas", 200, 100);
    Ciudad* sanCarlos = new Ciudad("San Carlos", 100, 200);
    Ciudad* sanRafael = new Ciudad("San Rafael", 150, 300);
    Ciudad* alvear = new Ciudad("Gral. Alvear", 250, 350);
    Ciudad* puntaAgua = new Ciudad("Punta del Agua", 300, 400);
    Ciudad* elNihuil = new Ciudad("El Nihuil", 150, 400);
    Ciudad* laJaula = new Ciudad("La Jaula", 100, 350);
    Ciudad* malargue = new Ciudad("Malargue", 100, 500);
	

    // 2. AGREGARLAS AL GRAFO
    redLogistica.agregarCiudad(mendoza);
    redLogistica.agregarCiudad(lasCatitas);
    redLogistica.agregarCiudad(sanCarlos);
    redLogistica.agregarCiudad(sanRafael);
    redLogistica.agregarCiudad(alvear);
    redLogistica.agregarCiudad(puntaAgua);
    redLogistica.agregarCiudad(elNihuil);
    redLogistica.agregarCiudad(laJaula);
    redLogistica.agregarCiudad(malargue);

    // 3. CARGAR LAS RUTAS (Aristas)
    // Usamos las distancias en KM extraídas exactamente de las tablas

    // Conexiones desde Mendoza
    redLogistica.conectarRuta(mendoza->getId(), lasCatitas->getId(), 91);  // Mendoza - Las Catitas
    redLogistica.conectarRuta(mendoza->getId(), sanCarlos->getId(), 106); // Mendoza - San Carlos

    // Conexiones desde Las Catitas
    redLogistica.conectarRuta(lasCatitas->getId(), alvear->getId(), 195); // Las Catitas - Gral. Alvear

    // Conexiones desde San Carlos
    redLogistica.conectarRuta(sanCarlos->getId(), sanRafael->getId(), 132); // San Carlos - San Rafael
    redLogistica.conectarRuta(sanCarlos->getId(), alvear->getId(), 216); // San Carlos - Gral. Alvear
    redLogistica.conectarRuta(sanCarlos->getId(), laJaula->getId(), 123); // San Carlos - La Jaula
    redLogistica.conectarRuta(sanCarlos->getId(), malargue->getId(), 222); // San Carlos - Malargue


    // Conexiones desde San Rafael
    redLogistica.conectarRuta(sanRafael->getId(), alvear->getId(), 85);  // San Rafael - Gral. Alvear
    redLogistica.conectarRuta(sanRafael->getId(), elNihuil->getId(), 73);  // San Rafael - El Nihuil
    redLogistica.conectarRuta(sanRafael->getId(), malargue->getId(), 186); // San Rafael - Malargue

    // Conexiones desde Gral. Alvear
    redLogistica.conectarRuta(alvear->getId(), puntaAgua->getId(), 93);  // Gral. Alvear - Punta del Agua
    redLogistica.conectarRuta(alvear->getId(), elNihuil->getId(), 150); // Gral. Alvear - El Nihuil

    // Conexiones hacia Malargue desde el Sur
    redLogistica.conectarRuta(puntaAgua->getId(), malargue->getId(), 230); // Punta del Agua - Malargue
    redLogistica.conectarRuta(elNihuil->getId(), malargue->getId(), 157); // El Nihuil - Malargue
    redLogistica.conectarRuta(laJaula->getId(), malargue->getId(), 109); // La Jaula - Malargue

    // 4. MOSTRAR LA RED
    std::cout << "--- ESTADO INICIAL DE LA RED LOGISTICA ---\n";
    redLogistica.imprimirMatriz();

    bool seguir = true;
    while (seguir) {
        int opcion = mostrarMenu();   // ← la función está disponible
        switch (opcion) {
        case 1: std::cout << "-> Opción 1 seleccionada.\n";
            break;
        case 2: agregarCiudad(redLogistica);
            break;
        case 3: std::cout << "-> Opción 2 seleccionada.\n";
            break;
        case 4: redLogistica.imprimirMatriz();
            break;
        case 5: std::cout << "-> Saliendo...\n"; seguir = false; 
            break;
        }
    }

    return 0;
}