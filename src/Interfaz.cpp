#include "Interfaz.h"
#include <iostream>
using namespace std;

Interfaz::Interfaz()
{
    // Dimensiones
    anchoVentana = 1000;
    altoVentana = 800;
    tamCasilla = 80;
    inicioX = 100;
    inicioY = 80;

    // Colores
    CasillaNormal = {45, 45, 45, 255};
    Laser1 = {32, 166, 199, 255};
    Laser2 = {199, 52, 79, 255};
    Jugador1 = {218, 217, 243, 255};
    Jugador2 = {175, 20, 55, 255};
    Espejo = {59, 132, 154, 255};

    // Seleccion
    filaSeleccionada = -1;
    columnaSeleccionada = -1;

    // Animacion
    animando = false;
    tiempoAnimacion = 0;

    // Menu principal
    pantalla = 0;
    salir = false;
}

void Interfaz::dibujarTablero()
{
    for (int f = 0; f < juego.getFilas(); f++)
    {
        for (int c = 0; c < juego.getColumnas(); c++)
        {
            dibujarCasilla(f, c);
            dibujarPieza(f, c);
        }
    }
}

void Interfaz::dibujarCasilla(int f, int c)
{
    int x = c * tamCasilla + inicioX;
    int y = f * tamCasilla + inicioY;

    // Fondo y borde
    if (animando && tiempoAnimacion >= 1.5f &&
        juego.getHuboImpacto() &&
        f == juego.getFilaImpacto() &&
        c == juego.getColumnaImpacto())
    {
        DrawRectangle(x, y, tamCasilla, tamCasilla, ORANGE);
    }
    else
    {
        DrawRectangle(x, y, tamCasilla, tamCasilla, CasillaNormal);
    }
    DrawRectangleLines(x, y, tamCasilla, tamCasilla, BLACK);

    int centroX = x + tamCasilla / 2;
    int centroY = y + tamCasilla / 2;

    int permitido = juego.colorPermitido(f, c);

    // Casilla restringida plateada
    if (permitido == 1)
    {
        DrawLineEx(
            {(float)centroX, (float)centroY - 20},
            {(float)centroX, (float)centroY + 20},
            5, Jugador1);

        DrawLineEx(
            {(float)centroX - 20, (float)centroY},
            {(float)centroX + 20, (float)centroY},
            5, Jugador1);
    }

    // Casilla restringida roja
    else if (permitido == 2)
    {
        DrawEllipse(centroX, centroY, 25, 15, Jugador2);
        DrawEllipse(centroX, centroY, 22, 12, CasillaNormal);
        DrawCircle(centroX, centroY, 9, Jugador2);
    }

    if (f == filaSeleccionada && c == columnaSeleccionada)
    {
        DrawRectangleLinesEx(
            {(float)x, (float)y, (float)tamCasilla, (float)tamCasilla},
            4,
            GREEN);
    }
}

void Interfaz::dibujarPieza(int f, int c)
{
    Pieza p = juego.getPieza(f, c);

    // Mostrar temporalmente la pieza destruida
    if (animando && juego.getHuboImpacto() &&
        f == juego.getFilaImpacto() &&
        c == juego.getColumnaImpacto())
    {
        p = juego.getPiezaDestruida();
    }

    if (p.estaVacia())
    {
        return;
    }

    int x = c * tamCasilla + inicioX;
    int y = f * tamCasilla + inicioY;

    int centroX = x + tamCasilla / 2;
    int centroY = y + tamCasilla / 2;

    int tipo = p.getTipo();
    int color = p.getColor();
    int orientacion = p.getOrientacion();

    Color colorPieza;

    if (color == 1)
    {
        colorPieza = Jugador1;
    }
    else
    {
        colorPieza = Jugador2;
    }

    // Fondo de la pieza
    if (tipo == 2 || tipo == 3)
    {
        if (animando && tiempoAnimacion >= 1.5f &&
            juego.getHuboImpacto() &&
            f == juego.getFilaImpacto() &&
            c == juego.getColumnaImpacto())
        {
            DrawRectangle(x + 10, y + 10, 60, 60, ORANGE);
        }
        else
        {
            DrawRectangle(x + 10, y + 10, 60, 60, CasillaNormal);
        }
    }
    else
    {
        DrawRectangle(x + 10, y + 10, 60, 60, colorPieza);
    }

    switch (tipo)
    {
    case 1:
        dibujarFaraon(centroX, centroY, orientacion);
        break;

    case 2:
        dibujarPiramide(centroX, centroY, orientacion, colorPieza);
        break;

    case 3:
        dibujarScarab(centroX, centroY, orientacion, colorPieza);
        break;

    case 4:
        dibujarAnubis(centroX, centroY, orientacion);
        break;

    case 5:
        dibujarEsfinge(centroX, centroY, orientacion);
        break;
    }
}

void Interfaz::dibujarEsfinge(int centroX, int centroY, int orientacion)
{
    switch (orientacion)
    {
    // Arriba
    case 0:
        DrawTriangle(
            {(float)centroX, (float)centroY - 20},
            {(float)centroX - 20, (float)centroY + 20},
            {(float)centroX + 20, (float)centroY + 20},
            BLACK);
        break;

    // Derecha
    case 1:
        DrawTriangle(
            {(float)centroX + 20, (float)centroY},
            {(float)centroX - 20, (float)centroY - 20},
            {(float)centroX - 20, (float)centroY + 20},
            BLACK);
        break;

    // Abajo
    case 2:
        DrawTriangle(
            {(float)centroX, (float)centroY + 20},
            {(float)centroX + 20, (float)centroY - 20},
            {(float)centroX - 20, (float)centroY - 20},
            BLACK);
        break;

    // Izquierda
    case 3:
        DrawTriangle(
            {(float)centroX - 20, (float)centroY},
            {(float)centroX + 20, (float)centroY + 20},
            {(float)centroX + 20, (float)centroY - 20},
            BLACK);
        break;
    }
}

void Interfaz::dibujarAnubis(int centroX, int centroY, int orientacion)
{
    DrawText("A", centroX - 10, centroY - 15, 30, BLACK);

    switch (orientacion)
    {
    // Proteccion arriba
    case 0:
        DrawLineEx(
            {(float)centroX - 25, (float)centroY - 25},
            {(float)centroX + 25, (float)centroY - 25},
            6, BLACK);
        break;

    // Proteccion derecha
    case 1:
        DrawLineEx(
            {(float)centroX + 25, (float)centroY - 25},
            {(float)centroX + 25, (float)centroY + 25},
            6, BLACK);
        break;

    // Proteccion abajo
    case 2:
        DrawLineEx(
            {(float)centroX - 25, (float)centroY + 25},
            {(float)centroX + 25, (float)centroY + 25},
            6, BLACK);
        break;

    // Proteccion izquierda
    case 3:
        DrawLineEx(
            {(float)centroX - 25, (float)centroY - 25},
            {(float)centroX - 25, (float)centroY + 25},
            6, BLACK);
        break;
    }
}

void Interfaz::dibujarScarab(int centroX, int centroY, int orientacion, Color colorPieza)
{
    switch (orientacion)
    {
    // Superior izquierda
    case 0:
        DrawLineEx(
            {(float)centroX - 23, (float)centroY - 23},
            {(float)centroX + 23, (float)centroY + 23},
            5, Espejo);

        DrawCircle(
            centroX - 23, centroY - 23,
            7, colorPieza);
        break;

    // Superior derecha
    case 1:
        DrawLineEx(
            {(float)centroX + 23, (float)centroY - 23},
            {(float)centroX - 23, (float)centroY + 23},
            5, Espejo);

        DrawCircle(
            centroX + 23, centroY - 23,
            7, colorPieza);
        break;

    // Inferior derecha
    case 2:
        DrawLineEx(
            {(float)centroX + 23, (float)centroY + 23},
            {(float)centroX - 23, (float)centroY - 23},
            5, Espejo);

        DrawCircle(
            centroX + 23, centroY + 23,
            7, colorPieza);
        break;

    // Inferior izquierda
    case 3:
        DrawLineEx(
            {(float)centroX - 23, (float)centroY + 23},
            {(float)centroX + 23, (float)centroY - 23},
            5, Espejo);

        DrawCircle(
            centroX - 23, centroY + 23,
            7, colorPieza);
        break;
    }
}

void Interfaz::dibujarPiramide(int centroX, int centroY, int orientacion, Color colorPieza)
{
    switch (orientacion)
    {
    case 0:
        DrawTriangle(
            {(float)centroX - 25, (float)centroY - 25},
            {(float)centroX - 25, (float)centroY + 25},
            {(float)centroX + 25, (float)centroY + 25},
            colorPieza);

        DrawLineEx(
            {(float)centroX - 25, (float)centroY - 25},
            {(float)centroX + 25, (float)centroY + 25},
            5, Espejo);
        break;

    case 1:
        DrawTriangle(
            {(float)centroX + 25, (float)centroY - 25},
            {(float)centroX - 25, (float)centroY - 25},
            {(float)centroX - 25, (float)centroY + 25},
            colorPieza);

        DrawLineEx(
            {(float)centroX + 25, (float)centroY - 25},
            {(float)centroX - 25, (float)centroY + 25},
            5, Espejo);
        break;

    case 2:
        DrawTriangle(
            {(float)centroX + 25, (float)centroY + 25},
            {(float)centroX + 25, (float)centroY - 25},
            {(float)centroX - 25, (float)centroY - 25},
            colorPieza);

        DrawLineEx(
            {(float)centroX + 25, (float)centroY + 25},
            {(float)centroX - 25, (float)centroY - 25},
            5, Espejo);
        break;

    case 3:
        DrawTriangle(
            {(float)centroX - 25, (float)centroY + 25},
            {(float)centroX + 25, (float)centroY + 25},
            {(float)centroX + 25, (float)centroY - 25},
            colorPieza);

        DrawLineEx(
            {(float)centroX - 25, (float)centroY + 25},
            {(float)centroX + 25, (float)centroY - 25},
            5, Espejo);
        break;
    }
}

void Interfaz::dibujarFaraon(int centroX, int centroY, int orientacion)
{
    switch (orientacion)
    {
    // Arriba
    case 0:
        DrawTriangle(
            {(float)centroX - 20, (float)centroY - 15},
            {(float)centroX - 15, (float)centroY + 5},
            {(float)centroX - 3, (float)centroY + 5},
            BLACK);

        DrawTriangle(
            {(float)centroX, (float)centroY - 20},
            {(float)centroX - 12, (float)centroY + 5},
            {(float)centroX + 12, (float)centroY + 5},
            BLACK);

        DrawTriangle(
            {(float)centroX + 20, (float)centroY - 15},
            {(float)centroX + 3, (float)centroY + 5},
            {(float)centroX + 15, (float)centroY + 5},
            BLACK);

        DrawRectangle(centroX - 15, centroY, 30, 12, BLACK);
        DrawRectangle(centroX - 15, centroY + 16, 30, 6, BLACK);
        break;

    // Derecha
    case 1:
        DrawTriangle(
            {(float)centroX + 15, (float)centroY - 20},
            {(float)centroX - 5, (float)centroY - 15},
            {(float)centroX - 5, (float)centroY - 3},
            BLACK);

        DrawTriangle(
            {(float)centroX + 20, (float)centroY},
            {(float)centroX - 5, (float)centroY - 12},
            {(float)centroX - 5, (float)centroY + 12},
            BLACK);

        DrawTriangle(
            {(float)centroX + 15, (float)centroY + 20},
            {(float)centroX - 5, (float)centroY + 3},
            {(float)centroX - 5, (float)centroY + 15},
            BLACK);

        DrawRectangle(centroX - 12, centroY - 15, 12, 30, BLACK);
        DrawRectangle(centroX - 22, centroY - 15, 6, 30, BLACK);
        break;

    // Abajo
    case 2:
        DrawTriangle(
            {(float)centroX + 20, (float)centroY + 15},
            {(float)centroX + 15, (float)centroY - 5},
            {(float)centroX + 3, (float)centroY - 5},
            BLACK);

        DrawTriangle(
            {(float)centroX, (float)centroY + 20},
            {(float)centroX + 12, (float)centroY - 5},
            {(float)centroX - 12, (float)centroY - 5},
            BLACK);

        DrawTriangle(
            {(float)centroX - 20, (float)centroY + 15},
            {(float)centroX - 3, (float)centroY - 5},
            {(float)centroX - 15, (float)centroY - 5},
            BLACK);

        DrawRectangle(centroX - 15, centroY - 12, 30, 12, BLACK);
        DrawRectangle(centroX - 15, centroY - 22, 30, 6, BLACK);
        break;

    // Izquierda
    case 3:
        DrawTriangle(
            {(float)centroX - 15, (float)centroY + 20},
            {(float)centroX + 5, (float)centroY + 15},
            {(float)centroX + 5, (float)centroY + 3},
            BLACK);

        DrawTriangle(
            {(float)centroX - 20, (float)centroY},
            {(float)centroX + 5, (float)centroY + 12},
            {(float)centroX + 5, (float)centroY - 12},
            BLACK);

        DrawTriangle(
            {(float)centroX - 15, (float)centroY - 20},
            {(float)centroX + 5, (float)centroY - 3},
            {(float)centroX + 5, (float)centroY - 15},
            BLACK);

        DrawRectangle(centroX, centroY - 15, 12, 30, BLACK);
        DrawRectangle(centroX + 16, centroY - 15, 6, 30, BLACK);
        break;
    }
}

void Interfaz::ejecutar()
{
    InitWindow(anchoVentana, altoVentana, "Khet 2.0");

    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    while (!WindowShouldClose() && !salir)
    {
        if (pantalla == 0)
        {
            procesarMenu();
        }
        else if (pantalla == 1)
        {
            actualizarAnimacion();
            procesarEntrada();
        }
        else if (pantalla == 2)
        {
            if (IsKeyPressed(KEY_ESCAPE))
                pantalla = 0;
        }

        BeginDrawing();

        ClearBackground(BLACK);

        if (pantalla == 0)
        {
            dibujarMenu();
        }
        else if (pantalla == 1)
        {
            dibujarTablero();
            dibujarTurno();
            DrawText("M: Menu principal", 690, 745, 22, WHITE);

            if (animando && tiempoAnimacion >= 1.5f)
            {
                dibujarLaser();
            }
        }
        else if (pantalla == 2)
        {
            dibujarControles();
        }

        EndDrawing();
    }

    CloseWindow();
}

void Interfaz::procesarEntrada()
{
    if (animando)
    {
        return;
    }

    if (IsKeyPressed(KEY_M))
    {
        pantalla = 0;
        return;
    }

    if (juego.getPartidaTerminada())
    {
        if (IsKeyPressed(KEY_R))
        {
            reiniciarPartida();
        }

        return;
    }
    // Cancelar seleccion
    if (IsKeyPressed(KEY_ESCAPE))
    {
        filaSeleccionada = -1;
        columnaSeleccionada = -1;
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();

        if (mouse.x >= inicioX &&
            mouse.x < inicioX + juego.getColumnas() * tamCasilla &&
            mouse.y >= inicioY &&
            mouse.y < inicioY + juego.getFilas() * tamCasilla)
        {
            int c = (mouse.x - inicioX) / tamCasilla;
            int f = (mouse.y - inicioY) / tamCasilla;

            Pieza p = juego.getPieza(f, c);

            // Seleccionar una pieza propia
            if (!p.estaVacia() && p.getColor() == juego.getTurno())
            {
                filaSeleccionada = f;
                columnaSeleccionada = c;
            }

            // Mover la pieza seleccionada
            else if (p.estaVacia() && filaSeleccionada != -1)
            {
                if (juego.moverPieza(filaSeleccionada,
                                     columnaSeleccionada, f, c))
                {
                    filaSeleccionada = -1;
                    columnaSeleccionada = -1;
                    iniciarAnimacion();
                    return;
                }
            }
        }
    }
    // Rotacion de piezas
    if (filaSeleccionada != -1)
    {
        if (IsKeyPressed(KEY_A))
        {
            if (juego.rotarPieza(filaSeleccionada,
                                 columnaSeleccionada, false))
            {
                filaSeleccionada = -1;
                columnaSeleccionada = -1;
                iniciarAnimacion();
                return;
            }
        }
        else if (IsKeyPressed(KEY_D))
        {
            if (juego.rotarPieza(filaSeleccionada,
                                 columnaSeleccionada, true))
            {
                filaSeleccionada = -1;
                columnaSeleccionada = -1;
                iniciarAnimacion();
                return;
            }
        }
    }
    // Intercambio de piezas
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) &&
        filaSeleccionada != -1)
    {
        Vector2 mouse = GetMousePosition();

        if (mouse.x >= inicioX &&
            mouse.x < inicioX + juego.getColumnas() * tamCasilla &&
            mouse.y >= inicioY &&
            mouse.y < inicioY + juego.getFilas() * tamCasilla)
        {
            int c = (mouse.x - inicioX) / tamCasilla;
            int f = (mouse.y - inicioY) / tamCasilla;

            if (juego.intercambiarPiezas(filaSeleccionada,
                                         columnaSeleccionada, f, c))
            {
                filaSeleccionada = -1;
                columnaSeleccionada = -1;
                iniciarAnimacion();
                return;
            }
        }
    }
}

void Interfaz::dibujarLaser()
{
    vector<Posicion> trayectoria = juego.getTrayectoria();

    Color colorLaser;

    if (juego.getColorLaser() == 1)
        colorLaser = Laser1;
    else
        colorLaser = Laser2;

    for (int i = 1; i < trayectoria.size(); i++)
    {
        int x1 = trayectoria[i - 1].columna * tamCasilla + inicioX + tamCasilla / 2;

        int y1 = trayectoria[i - 1].fila * tamCasilla + inicioY + tamCasilla / 2;

        int x2 = trayectoria[i].columna * tamCasilla + inicioX + tamCasilla / 2;

        int y2 = trayectoria[i].fila * tamCasilla + inicioY + tamCasilla / 2;

        DrawLineEx(
            {(float)x1, (float)y1},
            {(float)x2, (float)y2},
            4, colorLaser);
    }
}

void Interfaz::iniciarAnimacion()
{
    animando = true;
    tiempoAnimacion = 0;
}

void Interfaz::actualizarAnimacion()
{
    if (animando)
    {
        tiempoAnimacion += GetFrameTime();

        if (tiempoAnimacion >= 3.0f)
        {
            animando = false;
            tiempoAnimacion = 0;
        }
    }
}

void Interfaz::dibujarTurno()
{
    if (juego.getPartidaTerminada() && !animando)
    {
        if (juego.getGanador() == 1)
        {
            DrawText("Ganador: Jugador plateado",
                     100, 25, 30, Jugador1);
        }
        else
        {
            DrawText("Ganador: Jugador rojo",
                     100, 25, 30, Jugador2);
        }

        DrawText("Presiona R para jugar nuevamente",
                 100, 745, 22, WHITE);

        return;
    }

    int turno = juego.getTurno();

    if (animando)
    {
        turno = juego.getColorLaser();
    }

    if (turno == 1)
    {
        DrawText("Turno: Jugador plateado",
                 100, 25, 30, Jugador1);
    }
    else
    {
        DrawText("Turno: Jugador rojo",
                 100, 25, 30, Jugador2);
    }
}

void Interfaz::reiniciarPartida()
{
    juego = Juego();

    filaSeleccionada = -1;
    columnaSeleccionada = -1;

    animando = false;
    tiempoAnimacion = 0;
}

void Interfaz::dibujarMenu()
{
    DrawText("KHET 2.0", 300, 130, 80, Jugador1);
    DrawText("Estrategia laser", 365, 230, 30, GRAY);

    // Boton Jugar
    DrawRectangle(300, 330, 400, 70, CasillaNormal);
    DrawText("JUGAR", 440, 350, 30, WHITE);

    // Boton Controles
    DrawRectangle(300, 430, 400, 70, CasillaNormal);
    DrawText("CONTROLES", 405, 450, 30, WHITE);

    // Boton Salir
    DrawRectangle(300, 530, 400, 70, CasillaNormal);
    DrawText("SALIR", 450, 550, 30, WHITE);

    DrawText("Proyecto final - Programacion I",
             300, 740, 25, GRAY);
}

void Interfaz::procesarMenu()
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();

        Rectangle botonJugar = {300, 330, 400, 70};
        Rectangle botonControles = {300, 430, 400, 70};
        Rectangle botonSalir = {300, 530, 400, 70};

        if (CheckCollisionPointRec(mouse, botonJugar))
        {
            reiniciarPartida();
            pantalla = 1;
        }
        else if (CheckCollisionPointRec(mouse, botonControles))
        {
            pantalla = 2;
        }
        else if (CheckCollisionPointRec(mouse, botonSalir))
        {
            salir = true;
        }
    }
}

void Interfaz::dibujarControles()
{
    DrawText("CONTROLES", 300, 100, 60, Jugador1);

    DrawText("Click izquierdo: Seleccionar pieza",
             150, 230, 25, WHITE);

    DrawText("Click izquierdo en casilla vacia: Mover pieza",
             150, 290, 25, WHITE);

    DrawText("Click derecho: Intercambiar piezas con Scarab",
             150, 350, 25, WHITE);

    DrawText("A: Rotar hacia la izquierda",
             150, 410, 25, WHITE);

    DrawText("D: Rotar hacia la derecha",
             150, 470, 25, WHITE);

    DrawText("ESC: Deseleccionar pieza",
             150, 530, 25, WHITE);

    DrawText("R: Reiniciar al finalizar la partida",
             150, 590, 25, WHITE);

    DrawText("Presiona ESC para volver al menu",
             250, 730, 25, GRAY);

    DrawText("M: Volver al menu principal",
             150, 650, 25, WHITE);
}
