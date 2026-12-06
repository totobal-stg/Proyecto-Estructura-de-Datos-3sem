#include "Puntuaciones.h"
#include "Tablero.h"
#include "raylib.h"
#include <iostream>
#include <memory>
#include <string>

Color cremaCafe = { 245, 235, 210, 255 };  // #F5EBD2 
Color azulRey = { 0, 47, 167, 255 };   // #4169E1     

// Botón simple: se dibuja y devuelve true si se hizo clic.
bool boton(float x, float y, float w, float h, const char* texto) {
    Rectangle r{x, y, w, h};
    bool encima = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRec(r, encima ? DARKBLUE : azulRey);
    DrawText(texto, (int)x + 10, (int)(y + h / 2) - 10, 20, WHITE);
    return encima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Casilla (0..8) bajo el mouse para un tablero en (x,y) con casillas de 'tam' px; -1 si ninguna.
int casillaBajoMouse(int x, int y, int tam) {
    Vector2 m = GetMousePosition();
    if (m.x < x || m.y < y || m.x >= x + 3 * tam || m.y >= y + 3 * tam) return -1;
    return ((int)(m.y - y) / tam) * 3 + (int)(m.x - x) / tam;
}

// Dibuja el tablero; 'marca' pinta un borde (sugerencia o casilla seleccionada).
void dibujarTablero(const Tablero& t, int x, int y, int tam, int marca = -1) {
    for (int i = 0; i < 9; i++) {
        Rectangle r{(float)(x + (i % 3) * tam + 2), (float)(y + (i / 3) * tam + 2), (float)tam - 4, (float)tam - 4};
        DrawRectangleRec(r, t.obtener(i) ? ORANGE : LIGHTGRAY);
        if (t.obtener(i)) DrawText(std::to_string(t.obtener(i)).c_str(), (int)r.x + tam / 2 - 12, (int)r.y + tam / 2 - 20, 40, WHITE);
        if (i == marca) DrawRectangleLinesEx(r, 5, RED);
    }
}

// Clase abstracta: cada modo de juego dibuja y procesa un frame. (Abstracción y polimorfismo)
class Modo {
public:
    virtual ~Modo() = default;
    virtual bool ejecutar() = 0;   // true = volver al menú
};

// Modo manual: el jugador mueve las fichas con clic.
class ModoManual : public Modo {
public:
    ModoManual(int nivelElegido, std::string aliasJugador) : nivel(nivelElegido), alias(aliasJugador) { nuevoJuego(); }

    bool ejecutar() override {
        // Clic en una ficha: se mueve si está junto al vacío.
        if (!terminado && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            int i = casillaBajoMouse(40, 100, 150);
            if (i >= 0 && tablero.mover(i)) {
                movimientos++;
                sugerencia = -1;
                if (tablero == meta) {                 // Ganó: calcular y guardar puntos
                    terminado = true;
                    puntos = std::max(100, (nivel == 1 ? 1000 : 2000) - 10 * movimientos);
                    Puntuaciones::registrar(alias, puntos);
                }
            }
        }
        DrawText(("MANUAL - NIVEL " + std::to_string(nivel)).c_str(), 40, 30, 30, DARKBLUE);
        dibujarTablero(tablero, 40, 100, 150, sugerencia);
        DrawText(("Movimientos: " + std::to_string(movimientos)).c_str(), 540, 340, 20, BLACK);
        if (terminado) DrawText(("Resuelto! +" + std::to_string(puntos) + " puntos").c_str(), 40, 570, 28, DARKGREEN);

        if (boton(540, 100, 200, 40, "Nuevo juego")) nuevoJuego();
        // Nivel 1: A* sugiere el siguiente movimiento. Nivel 2: sin ayuda y con más puntos.
        if (nivel == 1 && boton(540, 160, 200, 40, "Sugerir") && !terminado) {
            std::vector<Tablero> camino = resolverAEstrella(tablero, meta);
            if (camino.size() > 1) sugerencia = camino[1].posicionVacio();  // La ficha a mover queda donde estará el vacío
        }
        return boton(540, 220, 200, 40, "Menu");
    }

private:
    int nivel, movimientos = 0, sugerencia = -1, puntos = 0;
    std::string alias;
    bool terminado = false;
    Tablero meta, tablero;

    void nuevoJuego() {
        tablero.mezclar(meta);
        movimientos = 0; sugerencia = -1; terminado = false;
    }
};

// Modo inteligente: el jugador elige inicio y meta y A* muestra la solución paso a paso.
class ModoInteligente : public Modo {
public:
    ModoInteligente() { inicio.mezclar(meta); }

    bool ejecutar() override {
        DrawText("MODO INTELIGENTE", 40, 30, 30, DARKBLUE);
        if (!viendoSolucion) {
            DrawText("Clic en una casilla y teclea 0-8 (0 = vacio)", 40, 70, 18, GRAY);
            DrawText("INICIO", 150, 105, 22, BLACK);
            DrawText("META", 520, 105, 22, BLACK);
            // Seleccionar casilla en inicio (tablero 0) o meta (tablero 1).
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                int a = casillaBajoMouse(60, 140, 110), b = casillaBajoMouse(410, 140, 110);
                if (a >= 0) { seleccion = 0; casilla = a; }
                if (b >= 0) { seleccion = 1; casilla = b; }
            }
            // Teclear un número intercambia fichas: el tablero siempre es válido.
            for (int ch = GetCharPressed(); ch > 0; ch = GetCharPressed())
                if (ch >= '0' && ch <= '8' && casilla >= 0) {
                    Tablero& t = (seleccion == 0) ? inicio : meta;
                    t.intercambiar(casilla, t.posicionDe(ch - '0'));
                    mensaje = "";
                }
            dibujarTablero(inicio, 60, 140, 110, seleccion == 0 ? casilla : -1);
            dibujarTablero(meta, 410, 140, 110, seleccion == 1 ? casilla : -1);
            DrawText(mensaje.c_str(), 40, 490, 20, RED);

            if (boton(40, 530, 220, 40, "Inicio aleatorio")) inicio.mezclar(meta);
            if (boton(290, 530, 220, 40, "Resolver (A*)")) resolver();
            return boton(540, 530, 220, 40, "Menu");
        }
        // Reproducción paso a paso.
        dibujarTablero(camino[paso], 235, 140, 110);
        DrawText(("Paso " + std::to_string(paso) + " / " + std::to_string(camino.size() - 1)).c_str(), 320, 490, 24, BLACK);
        if (paso > 0 && boton(40, 530, 220, 40, "Anterior")) paso--;
        if (paso + 1 < camino.size() && boton(290, 530, 220, 40, "Siguiente")) paso++;
        if (boton(540, 530, 220, 40, "Editar")) viendoSolucion = false;
        return false;
    }

private:
    Tablero inicio, meta;
    std::vector<Tablero> camino;
    size_t paso = 0;
    bool viendoSolucion = false;
    int seleccion = -1, casilla = -1;     // Tablero (0 inicio, 1 meta) y casilla en edición
    std::string mensaje;

    // Valida el problema y ejecuta A*.
    void resolver() {
        if (inicio == meta) { mensaje = "El inicio y la meta son iguales"; return; }
        camino = resolverAEstrella(inicio, meta);
        if (camino.empty()) { mensaje = "Sin solucion: esa meta no es alcanzable desde ese inicio"; return; }
        paso = 0;
        viendoSolucion = true;
    }
};

int main() {
    std::string alias = "Jugador";

    InitWindow(800, 620, "8-Puzzle con A*");
    SetTargetFPS(60);

    std::unique_ptr<Modo> modo;            // Modo activo (nullptr = menú)
    std::vector<Registro> reporte;
    bool verReporte = false, salir = false;

    while (!salir && !WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(cremaCafe);
        if (modo) {
            if (modo->ejecutar()) modo.reset();
        } else if (verReporte) {
            DrawText("REPORTE DE JUGADORES", 40, 30, 30, DARKBLUE);
            for (size_t i = 0; i < reporte.size() && i < 15; i++) {
                std::string linea = std::to_string(i + 1) + ".  " + reporte[i].alias + "   " + std::to_string(reporte[i].puntos) + " pts   " + reporte[i].fecha;
                DrawText(linea.c_str(), 60, 90 + (int)i * 28, 20, BLACK);
            }
            if (boton(290, 550, 220, 40, "Menu")) verReporte = false;
        } else {
            DrawText("8-PUZZLE", 300, 50, 50, DARKBLUE);
            DrawText(("Jugador: " + alias).c_str(), 300, 110, 20, GRAY);
            if (boton(250, 160, 300, 50, "Manual - Nivel 1")) modo = std::make_unique<ModoManual>(1, alias);
            if (boton(250, 230, 300, 50, "Manual - Nivel 2")) modo = std::make_unique<ModoManual>(2, alias);
            if (boton(250, 300, 300, 50, "Modo inteligente")) modo = std::make_unique<ModoInteligente>();
            if (boton(250, 370, 300, 50, "Reporte")) { reporte = Puntuaciones::cargar(); verReporte = true; }
            if (boton(250, 440, 300, 50, "Salir")) salir = true;
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

