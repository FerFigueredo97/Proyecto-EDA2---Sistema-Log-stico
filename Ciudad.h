#ifndef CIUDAD_H
#define CIUDAD_H
#include <string>

class Ciudad {
private:
    int id;
    std::string nombre;
    int x;
    int y;
	bool activa; // indica si la ciudad está activa o no

public:
    Ciudad(std::string p_nombre, int p_x, int p_y);
    int getId();
    std::string getNombre();
    int getX();
    int getY();
	bool estaActiva(); 
	void setId(int p_id);
    void setActiva(bool estado);
};

#endif