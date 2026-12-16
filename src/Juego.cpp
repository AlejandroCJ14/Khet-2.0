#include "Juego.h"

Juego::Juego() {
    turno = 1;
    ganador = 0;
    partidaTerminada = false;

    tablero.cargarClassic();
}

int Juego::getTurno() {
    return turno;
}

int Juego::getGanador() {
    return ganador;
}

bool Juego::getPartidaTerminada() {
    return partidaTerminada;
}

void Juego::mostrarTablero() {
    tablero.mostrarTableroColor();
}

void Juego::cambiarTurno() {
    turno = 3 - turno;
}

bool Juego::seleccionValida(int f, int c) {
    return !partidaTerminada &&
           tablero.posicionValida(f, c) &&
           !tablero.casillaVacia(f, c) &&
           tablero.getPieza(f, c).getColor() == turno;
}

bool Juego::moverPieza(int fi, int ci, int fd, int cd) {
    if (seleccionValida(fi, ci) &&
        tablero.moverPieza(fi, ci, fd, cd)) {

        finalizarTurno();
        return true;
    }

    return false;
}

bool Juego::rotarPieza(int f, int c, bool derecha) {
    if (seleccionValida(f, c) &&
        tablero.rotarPieza(f, c, derecha)) {

        finalizarTurno();
        return true;
    }

    return false;
}
bool Juego::intercambiarPiezas(int fi, int ci, int fd, int cd) {
    if (seleccionValida(fi, ci) &&
        tablero.intercambiarPiezas(fi, ci, fd, cd)) {

        finalizarTurno();
        return true;
    }

    return false;
}

void Juego::finalizarTurno() {
    laser.disparar(tablero, turno);

    if (laser.getHuboImpacto()) {
        Pieza p = laser.getPiezaDestruida();

        if (p.getTipo() == 1) {
            partidaTerminada = true;
            ganador = 3 - p.getColor();
            return;
        }
    }

    cambiarTurno();
}

int Juego::getFilas() {
    return tablero.getFilas();
}

int Juego::getColumnas() {
    return tablero.getColumnas();
}

Pieza Juego::getPieza(int f, int c) {
    return tablero.getPieza(f, c);
}

int Juego::colorPermitido(int f, int c) {
    return tablero.colorPermitido(f, c);
}

int Juego::getColorLaser() {
    return laser.getColorLaser();
}

bool Juego::pasoPor(int f, int c) {
    return laser.pasoPor(f, c);
}

bool Juego::getHuboImpacto() {
    return laser.getHuboImpacto();
}

int Juego::getFilaImpacto() {
    return laser.getFilaImpacto();
}

int Juego::getColumnaImpacto() {
    return laser.getColumnaImpacto();
}

Pieza Juego::getPiezaDestruida() {
    return laser.getPiezaDestruida();
}

std::vector<Posicion> Juego::getTrayectoria() {
    return laser.getTrayectoria();
}