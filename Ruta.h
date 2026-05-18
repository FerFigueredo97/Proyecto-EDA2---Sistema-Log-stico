#pragma once


class Ruta {
private:
	int id;
	double distancia;
	bool cortada;

public:
	Ruta(int idDestino, double distancia) : distancia(distancia), cortada(false) {}
	double getDistancia() const { return distancia; }
	bool estaCortada() const { return cortada; }
	void cortarRuta() { cortada = true; }
	void repararRuta() { cortada = false; }
};

