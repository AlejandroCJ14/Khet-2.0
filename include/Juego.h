#ifndef JUEGO_H
#define JUEGO_H

#include "Tablero.h"
#include "Laser.h"

class Juego
{
private:
    Tablero tablero;
    Laser laser;

    int turno;
    int ganador;
    bool partidaTerminada;

public:
    Juego();

    // getters
    int getTurno();
    int getGanador();
    bool getPartidaTerminada();

    void mostrarTablero();
    void cambiarTurno();
    bool seleccionValida(int f, int c);
    void finalizarTurno();

    // actions
    bool moverPieza(int fi, int ci, int fd, int cd);
    bool rotarPieza(int f, int c, bool derecha);
    bool intercambiarPiezas(int fi, int ci, int fd, int cd);

    int getFilas();
    int getColumnas();
    Pieza getPieza(int f, int c);
    int colorPermitido(int f, int c);
    int getColorLaser();
    bool pasoPor(int f, int c);
    bool getHuboImpacto();
    int getFilaImpacto();
    int getColumnaImpacto();
    Pieza getPiezaDestruida();
    std::vector<Posicion> getTrayectoria();
};

#endif