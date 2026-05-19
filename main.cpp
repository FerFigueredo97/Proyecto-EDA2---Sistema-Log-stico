#include <iostream>
#include "Grafo.h"
#include "Menu.h"
#include "Viaje.h" 
#include "AltaBaja.h"

int main() {
    Grafo redLogistica;

    // 1. CREAR LAS CIUDADES (Nodos)
    // Asignamos un ID único a cada una de las 9 ciudades relevadas.
    // (Las coordenadas X e Y son inventadas por ahora, se ajustarán cuando pongamos el TImage).
    Ciudad* mendoza = new Ciudad("Mendoza Capital", 100, 100);
    Ciudad* lasCatitas = new Ciudad("Las Catitas", 200, 100);
    Ciudad* mirador = new Ciudad("El Mirador", 100, 150);
    Ciudad* sanCarlos = new Ciudad("San Carlos", 100, 200);
    Ciudad* alvear = new Ciudad("Gral Alvear", 250, 350);
    Ciudad* mayo = new Ciudad("25 de Mayo", 150, 350);
    Ciudad* sanRafael = new Ciudad("San Rafael", 150, 300);
    Ciudad* laJaula = new Ciudad("La Jaula", 100, 350);
    Ciudad* punta = new Ciudad("La Punta", 200, 350);
    Ciudad* sosneado = new Ciudad("El Sosneado", 300, 150);
    Ciudad* malargue = new Ciudad("Malargue", 100, 500);

    // 2. AGREGARLAS AL GRAFO
    redLogistica.agregarCiudad(mendoza);
    redLogistica.agregarCiudad(lasCatitas);
    redLogistica.agregarCiudad(mirador);
    redLogistica.agregarCiudad(sanCarlos);
    redLogistica.agregarCiudad(alvear);
    redLogistica.agregarCiudad(mayo);
    redLogistica.agregarCiudad(sanRafael);
    redLogistica.agregarCiudad(laJaula);
    redLogistica.agregarCiudad(punta);
    redLogistica.agregarCiudad(sosneado);
    redLogistica.agregarCiudad(malargue);

    // 3. CARGAR LAS RUTAS
    // MENDOZA A GRAL ALVEAR
    // Camino A Mendoza → Las Catitas → Gral Alvear
    redLogistica.conectarRuta(mendoza->getId(), lasCatitas->getId(), 91, "RN7");
    redLogistica.conectarRuta(lasCatitas->getId(), alvear->getId(), 197, "RP 153");

    // Camino B: Mendoza → San Carlos → Gral Alvear
    redLogistica.conectarRuta(mendoza->getId(), sanCarlos->getId(), 106, "RN 40");
    redLogistica.conectarRuta(sanCarlos->getId(), alvear->getId(), 216, "RN 143");

    // Camino C: Mendoza → El Mirador → Gral Alvear
    redLogistica.conectarRuta(mendoza->getId(), mirador->getId(), 115, "RN 71");
    redLogistica.conectarRuta(mirador->getId(), alvear->getId(), 175, "RN 153");

    // GRAL ALVEAR A MALARGUE
    // Camino A: Gral Alvear → San Rafael → Malargue
    redLogistica.conectarRuta(alvear->getId(), sanRafael->getId(), 70, "RN 143");
    redLogistica.conectarRuta(sanRafael->getId(), malargue->getId(), 147, "RN 144");

    // Camino B: Gral Alvear → 25 de Mayo → Malargue
    redLogistica.conectarRuta(alvear->getId(), mayo->getId(), 305, "RN 151");
    redLogistica.conectarRuta(mayo->getId(), malargue->getId(), 200, "RN 40");

    // Camino C: Gral Alvear → San Rafael → La Jaula → Malargue
    redLogistica.conectarRuta(sanRafael->getId(), laJaula->getId(), 89, "RP 150");
    redLogistica.conectarRuta(laJaula->getId(), malargue->getId(), 50, "RP 101");

    // MENDOZA A MALARGUE
    // Camino A: Mendoza → Malargue directo
    redLogistica.conectarRuta(mendoza->getId(), malargue->getId(), 293, "RN 40");

    // Camino B: Mendoza → El Sosneado → Malargue
    redLogistica.conectarRuta(mendoza->getId(), sosneado->getId(), 252, "RP 101");
    redLogistica.conectarRuta(sosneado->getId(), malargue->getId(), 43, "RN 40");

    // Camino C: Mendoza → La Punta → Malargue
    redLogistica.conectarRuta(mendoza->getId(), punta->getId(), 234, "RN 7");
    redLogistica.conectarRuta(punta->getId(), malargue->getId(), 384, "RN 146");

    // 4. MOSTRAR LA RED
    std::cout << "--- ESTADO INICIAL DE LA RED LOGISTICA ---\n";
    redLogistica.imprimirMatriz();

    bool seguir = true;
    while (seguir) {
        int opcion = mostrarMenu();
        switch (opcion) {
        case 1:
            //Iniciar viaje (ruta más corta)
            iniciarViaje(redLogistica);
            break;
        case 2:
            //Habilitar/deshabilitar ruta
            gestionarRuta(redLogistica);
            break;
        case 3:
            //Mostrar la matriz de adyacencia
            redLogistica.imprimirMatriz();
            break;
        case 4:
            //Agregar una nueva ciudad a la red
            break;
        case 5:
            //Salir del programa
            std::cout << "-> Saliendo...\n";
            seguir = false;
            break;
        default:
            std::cout << "Opción no reconocida. Intente de nuevo.\n";
            break;
        }
    }
    return 0;
}
