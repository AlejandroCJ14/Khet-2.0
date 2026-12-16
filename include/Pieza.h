#ifndef PIEZA_H // comprueba si pieza_h todavia no esta definida
#define PIEZA_H // defina pieza_h

class Pieza
{
private:
    int tipo;
    int color;
    int orientacion;

    // setters
    void setTipo(int t);
    void setColor(int c);

public:
    Pieza();
    Pieza(int t, int c, int o);

    // getters
    int getTipo();
    int getColor();
    int getOrientacion();

    // setter
    void setOrientacion(int o);

    void rotarDerecha();
    void rotarIzquierda();
    bool estaVacia();
    void eliminar();
};

#endif // termina la condicion ifndef PIEZA_H