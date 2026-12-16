#include "Laser.h"
#include <iostream>

using namespace std;

int Laser::getColorLaser()
{
    return colorLaser;
}

void Laser::avanzar(int &f, int &c, int direccion)
{
    if (direccion == 0)
        f--;
    if (direccion == 1)
        c++;
    if (direccion == 2)
        f++;
    if (direccion == 3)
        c--;
}

void Laser::disparar(Tablero &t, int color)
{
    trayectoria.clear();
    colorLaser = 0;

    huboImpacto = false;
    filaImpacto = -1;
    columnaImpacto = -1;
    piezaDestruida.eliminar();

    int f, c;

    if (color == 1)
    {
        f = 7;
        c = 9;
    }
    else if (color == 2)
    {
        f = 0;
        c = 0;
    }
    else
    {
        return;
    }

    Pieza p = t.getPieza(f, c);

    if (p.getTipo() != 5 || p.getColor() != color)
        return;

    colorLaser = color;

    int direccion = p.getOrientacion();

    trayectoria.push_back({f, c, direccion});

    recorrer(t, f, c, direccion);
}

void Laser::recorrer(Tablero &t, int f, int c, int direccion)
{
    avanzar(f, c, direccion);

    if (!t.posicionValida(f, c))
        return;

    if (pasoPor(f, c, direccion))
        return;

    trayectoria.push_back({f, c, direccion});

    if (t.casillaVacia(f, c))
    {
        recorrer(t, f, c, direccion);
        return;
    }

    Pieza p = t.getPieza(f, c);
    int tipo = p.getTipo();

    if (tipo == 1)
    {
        destruirPieza(t, f, c);
        return;
    }

    if (tipo == 5)
        return;

    if (tipo == 4)
    {
        int orientacion = p.getOrientacion();
        int ladoImpacto = (direccion + 2) % 4;

        if (ladoImpacto != orientacion)
            destruirPieza(t, f, c);

        return;
    }

    if (tipo == 3)
    {
        int orientacion = p.getOrientacion();

        int nuevaDireccion = reflejarScarab(orientacion, direccion);

        recorrer(t, f, c, nuevaDireccion);

        return;
    }

    if (tipo == 2)
    {
        int orientacion = p.getOrientacion();

        int nuevaDireccion = reflejarPiramide(orientacion, direccion);

        if (nuevaDireccion == -1)
            destruirPieza(t, f, c);
        else
            recorrer(t, f, c, nuevaDireccion);

        return;
    }
}

void Laser::mostrarTrayectoria()
{
    for (int i = 0; i < trayectoria.size(); i++)
    {
        cout << "(" << trayectoria[i].fila << ","
             << trayectoria[i].columna << ")" << endl;
    }
}

bool Laser::pasoPor(int f, int c)
{
    for (int i = 0; i < trayectoria.size(); i++)
    {
        if (trayectoria[i].fila == f &&
            trayectoria[i].columna == c)
        {
            return true;
        }
    }

    return false;
}

int Laser::reflejarScarab(int orientacion, int direccion)
{
    if (orientacion % 2 == 0)
    {
        return 3 - direccion;
    }

    if (direccion % 2 == 0)
    {
        return direccion + 1;
    }

    return direccion - 1;
}

int Laser::reflejarPiramide(int orientacion, int direccion)
{
    int ladoImpacto = (direccion + 2) % 4;

    int lado1 = orientacion;
    int lado2 = (orientacion + 1) % 4;

    if (ladoImpacto == lado1 || ladoImpacto == lado2)
    {
        return reflejarScarab(orientacion, direccion);
    }

    return -1;
}

bool Laser::pasoPor(int f, int c, int direccion)
{
    for (int i = 0; i < trayectoria.size(); i++)
    {
        if (trayectoria[i].fila == f &&
            trayectoria[i].columna == c &&
            trayectoria[i].direccion == direccion)
        {
            return true;
        }
    }

    return false;
}

void Laser::destruirPieza(Tablero &t, int f, int c) {
    huboImpacto = true;
    filaImpacto = f;
    columnaImpacto = c;
    piezaDestruida = t.getPieza(f, c);

    t.eliminarPieza(f, c);
}

bool Laser::getHuboImpacto() {
    return huboImpacto;
}

int Laser::getFilaImpacto() {
    return filaImpacto;
}

int Laser::getColumnaImpacto() {
    return columnaImpacto;
}

Pieza Laser::getPiezaDestruida() {
    return piezaDestruida;
}

std::vector<Posicion> Laser::getTrayectoria() {
    return trayectoria;
}