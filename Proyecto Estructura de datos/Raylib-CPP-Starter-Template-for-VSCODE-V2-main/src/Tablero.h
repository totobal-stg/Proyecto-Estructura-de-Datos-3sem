#pragma once
#include <algorithm>
#include <array>
#include <vector>

// Un estado del 8-puzzle. El 0 es el espacio vacío.
class Tablero {
public:
    Tablero();                                   // Estado meta estándar: 1..8, 0
    int obtener(int i) const { return c[i]; }    // Ficha en la casilla i
    int posicionDe(int ficha) const;             // Casilla donde está una ficha
    int posicionVacio() const { return posicionDe(0); }
    bool mover(int i);                           // Mueve la ficha i si está junto al vacío
    void intercambiar(int a, int b) { std::swap(c[a], c[b]); }  // Solo para el editor
    std::vector<Tablero> sucesores() const;      // Estados alcanzables en 1 movimiento
    bool resoluble(const Tablero& meta) const;   // ¿Se puede llegar a la meta?
    void mezclar(const Tablero& meta);           // Estado aleatorio resoluble
    bool operator==(const Tablero& o) const { return c == o.c; }
    int clave() const;                           // Número único por estado
private:
    std::array<int, 9> c;
    int inversiones() const;
};

// A*: devuelve la lista de estados desde 'inicio' hasta 'meta' (vacía si no hay solución).
std::vector<Tablero> resolverAEstrella(const Tablero& inicio, const Tablero& meta);
