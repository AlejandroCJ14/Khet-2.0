#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "Juego.h"
#include "raylib.h"

class Interfaz
{
private:
    Juego juego;

    // Dimensiones
    int anchoVentana;
    int altoVentana;
    int tamCasilla;
    int inicioX;
    int inicioY;

    // Paleta de colores
    Color CasillaNormal;
    Color Laser1;
    Color Laser2;
    Color Jugador1;
    Color Jugador2;
    Color Espejo;

    void dibujarTablero();
    void dibujarCasilla(int f, int c);
    void dibujarPieza(int f, int c);
    void dibujarLaser();

    void dibujarFaraon(int centroX, int centroY, int orientacion);
void dibujarPiramide(int centroX, int centroY, int orientacion, Color colorPieza);
void dibujarScarab(int centroX, int centroY, int orientacion, Color colorPieza);
void dibujarAnubis(int centroX, int centroY, int orientacion);
void dibujarEsfinge(int centroX, int centroY, int orientacion);

int filaSeleccionada;
int columnaSeleccionada;

void procesarEntrada();

bool animando;
float tiempoAnimacion;

void iniciarAnimacion();
void actualizarAnimacion();

void dibujarTurno();

void reiniciarPartida();

int pantalla;
bool salir;

void dibujarMenu();
void procesarMenu();
void dibujarControles();

public:
    Interfaz();
    void ejecutar();
};

#endif