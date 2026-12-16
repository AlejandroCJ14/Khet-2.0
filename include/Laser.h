#ifndef LASER_H
#define LASER_H

#include "Tablero.h"
#include <vector>

// using namespace std; recomendacion de la ia no usar namespace por conflicto de nombre en archivos.h

struct Posicion
{
    int fila;
    int columna;
    int direccion;
};

class Laser
{
private:
    std::vector<Posicion> trayectoria;
    int colorLaser = 0;

    void avanzar(int &f, int &c, int direccion);
    void recorrer(Tablero &t, int f, int c, int direccion);

    int reflejarScarab(int orientacion, int direccion);
    int reflejarPiramide(int orientacion, int direccion);

    bool pasoPor(int f, int c, int direccion);

    bool huboImpacto = false;
    int filaImpacto = -1;
    int columnaImpacto = -1;
    Pieza piezaDestruida;

    void destruirPieza(Tablero &t, int f, int c);

public:
    void disparar(Tablero &t, int color);
    void mostrarTrayectoria();
    bool pasoPor(int f, int c);

    //getters
    int getColorLaser();
    bool getHuboImpacto();
    int getFilaImpacto();
    int getColumnaImpacto();
    Pieza getPiezaDestruida();

    std::vector<Posicion> getTrayectoria();
};

#endif