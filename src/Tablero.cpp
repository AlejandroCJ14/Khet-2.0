#include "Tablero.h"
#include "Laser.h"
#include <iostream>
#include <cstdlib>
using namespace std;

Tablero::Tablero()
{
    filas = 8;
    columnas = 10;
}

bool Tablero::posicionValida(int f, int c)
{
    if (f >= 0 && f < filas && c >= 0 && c < columnas)
    {
        return true;
    }
    return false;
}

int Tablero::getFilas()
{
    return filas;
}

int Tablero::getColumnas()
{
    return columnas;
}

Pieza Tablero::getPieza(int f, int c)
{
    if (posicionValida(f, c))
    {
        return m[f][c];
    }

    return Pieza();
}

void Tablero::setPieza(int f, int c, Pieza p)
{
    if (posicionValida(f, c))
    {
        m[f][c] = p;
    }
}

void Tablero::eliminarPieza(int f, int c)
{
    if (posicionValida(f, c))
    {
        m[f][c] = Pieza();
    }
}

bool Tablero::casillaVacia(int f, int c)
{
    if (posicionValida(f, c))
    {
        return m[f][c].estaVacia();
    }
    return false;
}

bool Tablero::moverPieza(int fi, int ci, int fd, int cd)
{
    if (posicionValida(fi, ci) &&
        !casillaVacia(fi, ci) &&
        casillaVacia(fd, cd) &&
        distanciaValida(fi, ci, fd, cd) &&
        casillaPermitida(fd, cd, m[fi][ci].getColor()) &&
        m[fi][ci].getTipo() != 5)
    {

        m[fd][cd] = m[fi][ci];
        eliminarPieza(fi, ci);
        return true;
    }

    return false;
}

bool Tablero::intercambiarPiezas(int fi, int ci, int fd, int cd)
{
    if (posicionValida(fi, ci) &&
        posicionValida(fd, cd) &&
        !casillaVacia(fi, ci) &&
        !casillaVacia(fd, cd) &&
        distanciaValida(fi, ci, fd, cd) &&
        casillaPermitida(fd, cd, m[fi][ci].getColor()) &&
        casillaPermitida(fi, ci, m[fd][cd].getColor()) &&
        m[fi][ci].getTipo() == 3 &&
        (m[fd][cd].getTipo() == 2 || m[fd][cd].getTipo() == 4))
    {

        Pieza aux = m[fi][ci];
        m[fi][ci] = m[fd][cd];
        m[fd][cd] = aux;
        return true;
    }

    return false;
}

bool Tablero::rotarPieza(int f, int c, bool derecha)
{
    if (rotacionValida(f, c, derecha))
    {
        
        if (derecha)
            m[f][c].rotarDerecha();
        else
            m[f][c].rotarIzquierda();

        return true;
    }

    return false;
}

void Tablero::vaciarTablero(int f, int c)
{
    if (f == filas)
        return;

    if (c == columnas)
    {
        vaciarTablero(f + 1, 0);
        return;
    }

    eliminarPieza(f, c);
    vaciarTablero(f, c + 1);
}

void Tablero::mostrarTablero(int f, int c)
{
    if (f == filas)
        return;

    if (c == columnas)
    {
        cout << endl;
        mostrarTablero(f + 1, 0);
        return;
    }

    cout << m[f][c].getTipo() << " ";
    mostrarTablero(f, c + 1);
}

void Tablero::cargarClassic()
{
    vaciarTablero();

    // Esfinges
    setPieza(0, 0, Pieza(5, 2, 2));
    setPieza(7, 9, Pieza(5, 1, 0));

    // Faraones
    setPieza(0, 5, Pieza(1, 2, 2));
    setPieza(7, 4, Pieza(1, 1, 0));

    // Anubis rojos
    setPieza(0, 4, Pieza(4, 2, 2));
    setPieza(0, 6, Pieza(4, 2, 2));

    // Anubis plateados
    setPieza(7, 3, Pieza(4, 1, 0));
    setPieza(7, 5, Pieza(4, 1, 0));

    // Scarabs rojos
    setPieza(3, 4, Pieza(3, 2, 0));
    setPieza(3, 5, Pieza(3, 2, 1));

    // Scarabs plateados
    setPieza(4, 4, Pieza(3, 1, 3));
    setPieza(4, 5, Pieza(3, 1, 2));

    // Piramides rojas
    setPieza(0, 7, Pieza(2, 2, 1));
    setPieza(1, 2, Pieza(2, 2, 2));
    setPieza(3, 0, Pieza(2, 2, 0));
    setPieza(3, 7, Pieza(2, 2, 1));
    setPieza(4, 0, Pieza(2, 2, 1));
    setPieza(4, 7, Pieza(2, 2, 0));
    setPieza(5, 6, Pieza(2, 2, 1));

    // Piramides plateadas
    setPieza(2, 3, Pieza(2, 1, 3));
    setPieza(3, 2, Pieza(2, 1, 2));
    setPieza(3, 9, Pieza(2, 1, 3));
    setPieza(4, 2, Pieza(2, 1, 3));
    setPieza(4, 9, Pieza(2, 1, 2));
    setPieza(6, 7, Pieza(2, 1, 0));
    setPieza(7, 2, Pieza(2, 1, 3));
}

int Tablero::colorPermitido(int f, int c)
{
    if (!posicionValida(f, c))
        return -1;

    // Casillas exclusivas rojas
    if (c == 0 || (c == 8 && (f == 0 || f == 7)))
        return 2;

    // Casillas exclusivas plateadas
    if (c == 9 || (c == 1 && (f == 0 || f == 7)))
        return 1;

    return 0;
}

bool Tablero::casillaPermitida(int f, int c, int color)
{
    int permitido = colorPermitido(f, c);

    return (color == 1 || color == 2) &&
           (permitido == 0 || permitido == color);
}

bool Tablero::distanciaValida(int fi, int ci, int fd, int cd)
{
    int df = abs(fd - fi);
    int dc = abs(cd - ci);

    return df <= 1 && dc <= 1 && (df + dc > 0);
}

bool Tablero::rotacionValida(int f, int c, bool derecha)
{
    if (!posicionValida(f, c) || casillaVacia(f, c))
        return false;

    int orientacion = m[f][c].getOrientacion();
    int tipo = m[f][c].getTipo();
    int color = m[f][c].getColor();
    int nuevaOrientacion;

    if (derecha)
        nuevaOrientacion = (orientacion + 1) % 4;
    else
        nuevaOrientacion = (orientacion + 3) % 4;

    // Las demas piezas pueden rotar libremente
    if (tipo != 5)
        return true;

    // Esfinge roja
    if (color == 2)
        return nuevaOrientacion == 1 || nuevaOrientacion == 2;

    // Esfinge plateada
    if (color == 1)
        return nuevaOrientacion == 0 || nuevaOrientacion == 3;

    return false;
}

void Tablero::mostrarTableroColor(int f, int c)
{
    if (f == filas)
        return;

    if (c == columnas)
    {
        cout << endl;
        mostrarTableroColor(f + 1, 0);
        return;
    }

    int color = m[f][c].getColor();
    int tipo = m[f][c].getTipo();

    if (color == 0)
        cout << "\033[40;37m";
    if (color == 1)
        cout << "\033[47;30m";
    if (color == 2)
        cout << "\033[48;2;120;0;0m\033[37m";

    cout << " " << tipo << " " << "\033[0m";

    mostrarTableroColor(f, c + 1);
}

void Tablero::mostrarTableroColor(Laser &l, int f, int c)
{
    if (f == filas)
        return;

    if (c == columnas)
    {
        cout << endl;
        mostrarTableroColor(l, f + 1, 0);
        return;
    }

    int color = m[f][c].getColor();
    int tipo = m[f][c].getTipo();

    // Comprobar si la casilla corresponde al impacto
    bool esImpacto = l.getHuboImpacto() &&
                     f == l.getFilaImpacto() &&
                     c == l.getColumnaImpacto();

    // Recuperar el tipo de la pieza destruida
    if (esImpacto)
    {
        tipo = l.getPiezaDestruida().getTipo();
    }

    // Color del fondo
    if (esImpacto)
        cout << "\033[48;2;255;165;0m\033[30m";
    else if (color == 0)
        cout << "\033[40;37m";
    else if (color == 1)
        cout << "\033[47;30m";
    else if (color == 2)
        cout << "\033[48;2;120;0;0m\033[37m";

    // Color del texto si el laser paso por la casilla
    if (l.pasoPor(f, c) && !esImpacto)
    {
        if (l.getColorLaser() == 2)
            cout << "\033[38;2;255;100;100m";

        if (l.getColorLaser() == 1)
            cout << "\033[94m";
    }

    cout << " " << tipo << " " << "\033[0m";

    mostrarTableroColor(l, f, c + 1);
}