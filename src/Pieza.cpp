#include "Pieza.h" // incluye la clase pieza para que reconozca los atributos

// contructores
Pieza::Pieza()
{
    tipo = 0;
    color = 0;
    orientacion = 0;
}

Pieza::Pieza(int t, int c, int o) : Pieza()
{
    if (t >= 1 && t <= 5 &&
        c >= 1 && c <= 2 &&
        o >= 0 && o <= 3)
    {

        setTipo(t);
        setColor(c);
        setOrientacion(o);
    }
}

// getters
int Pieza::getTipo()
{
    return tipo;
}

int Pieza::getColor()
{
    return color;
}

int Pieza::getOrientacion()
{
    return orientacion;
}

// setters
void Pieza::setTipo(int t)
{
    if (t <= 5 && t >= 0)
    {
        tipo = t;
    }
}

void Pieza::setColor(int c)
{
    if (c <= 2 && c >= 0)
    {
        color = c;
    }
}

void Pieza::setOrientacion(int o)
{
    if (o <= 3 && o >= 0 && !estaVacia())
    {
        orientacion = o;
    }
}

void Pieza::rotarDerecha()
{
    if (!estaVacia())
        orientacion = (orientacion + 1) % 4;
}

void Pieza::rotarIzquierda()
{
    if (!estaVacia())
        orientacion = (orientacion + 3) % 4;
}

bool Pieza::estaVacia()
{
    return tipo == 0;
}

void Pieza::eliminar()
{
    tipo = 0;
    color = 0;
    orientacion = 0;
}