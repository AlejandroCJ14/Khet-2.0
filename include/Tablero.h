#ifndef TABLERO_H
#define TABLERO_H

#include "Pieza.h"

class Laser;

class Tablero
{
private:
    static const int MAX = 10;

    Pieza m[MAX][MAX];
    int filas;
    int columnas;

public:
    Tablero();
    Tablero(int f, int c);

    bool posicionValida(int f, int c);

    int getFilas();
    int getColumnas();
    Pieza getPieza(int f, int c);

    void setPieza(int f, int c, Pieza p);

    void eliminarPieza(int f, int c);

    bool casillaVacia(int f, int c);

    bool moverPieza(int fi, int ci, int fd, int cd);

    bool intercambiarPiezas(int fi, int ci, int fd, int cd);

    bool rotarPieza(int f, int c, bool derecha);

    void vaciarTablero(int f = 0, int c = 0);

    void mostrarTablero(int f = 0, int c = 0);

    void cargarClassic();

    int colorPermitido(int f, int c);

    bool casillaPermitida(int f, int c, int color);

    bool distanciaValida(int fi, int ci, int fd, int cd);

    bool rotacionValida(int f, int c, bool derecha);

    void mostrarTableroColor(int f = 0, int c = 0);

    void mostrarTableroColor(Laser &l, int f = 0, int c = 0);
};

#endif