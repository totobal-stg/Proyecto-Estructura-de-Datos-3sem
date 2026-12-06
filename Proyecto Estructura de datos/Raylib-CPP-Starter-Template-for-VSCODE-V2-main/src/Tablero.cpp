#include "Tablero.h"
#include <cstdlib>
#include <functional>
#include <queue>
#include <random>
#include <unordered_map>

Tablero::Tablero() {
    for (int i = 0; i < 9; i++) c[i] = (i + 1) % 9;
}

int Tablero::posicionDe(int ficha) const {
    for (int i = 0; i < 9; i++)
        if (c[i] == ficha) return i;
    return -1;
}

// Dos casillas son vecinas si están a distancia 1 (arriba, abajo, izquierda, derecha).
static bool vecinas(int a, int b) {
    return std::abs(a / 3 - b / 3) + std::abs(a % 3 - b % 3) == 1;
}

// Regla del juego: solo se mueve una ficha pegada al espacio vacío.
bool Tablero::mover(int i) {
    int vacio = posicionVacio();
    if (i < 0 || i > 8 || !vecinas(i, vacio)) return false;
    std::swap(c[i], c[vacio]);
    return true;
}

// Cada vecino del vacío genera un estado nuevo.
std::vector<Tablero> Tablero::sucesores() const {
    std::vector<Tablero> lista;
    for (int i = 0; i < 9; i++) {
        Tablero t = *this;
        if (t.mover(i)) lista.push_back(t);
    }
    return lista;
}

// Cuenta pares de fichas en orden inverso (sin contar el vacío).
int Tablero::inversiones() const {
    int n = 0;
    for (int i = 0; i < 9; i++)
        for (int j = i + 1; j < 9; j++)
            if (c[i] && c[j] && c[i] > c[j]) n++;
    return n;
}

// En 3x3, dos estados son alcanzables si sus inversiones tienen la misma paridad.
bool Tablero::resoluble(const Tablero& meta) const {
    return inversiones() % 2 == meta.inversiones() % 2;
}

// Baraja hasta obtener un estado distinto de la meta y con solución.
void Tablero::mezclar(const Tablero& meta) {
    static std::mt19937 azar{std::random_device{}()};
    do { std::shuffle(c.begin(), c.end(), azar); } while (!resoluble(meta) || *this == meta);
}

// Codifica el tablero en base 9 (cabe en un int).
int Tablero::clave() const {
    int k = 0;
    for (int i = 0; i < 9; i++) k = k * 9 + c[i];
    return k;
}

// Heurística: suma de distancias Manhattan de cada ficha a su lugar en la meta.
static int manhattan(const Tablero& t, const Tablero& meta) {
    int suma = 0;
    for (int f = 1; f <= 8; f++) {
        int a = t.posicionDe(f), m = meta.posicionDe(f);
        suma += std::abs(a / 3 - m / 3) + std::abs(a % 3 - m % 3);
    }
    return suma;
}

struct Nodo { Tablero t; int g; int padre; };   // g = movimientos hechos; padre = índice del nodo previo

std::vector<Tablero> resolverAEstrella(const Tablero& inicio, const Tablero& meta) {
    std::vector<Tablero> camino;
    if (!inicio.resoluble(meta)) return camino;

    std::vector<Nodo> nodos;                                   // Árbol de búsqueda
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<>> abierta; // (f, nodo)
    std::unordered_map<int, int> mejorG;                       // Mejor g conocido por estado

    nodos.push_back({inicio, 0, -1});
    abierta.push({manhattan(inicio, meta), 0});
    mejorG[inicio.clave()] = 0;

    while (!abierta.empty()) {
        int idx = abierta.top().second;                        // Nodo con menor f = g + h
        abierta.pop();
        Nodo n = nodos[idx];
        if (n.g > mejorG[n.t.clave()]) continue;               // Entrada vieja

        if (n.t == meta) {                                     // Reconstruir camino hacia atrás
            for (int i = idx; i != -1; i = nodos[i].padre) camino.push_back(nodos[i].t);
            std::reverse(camino.begin(), camino.end());
            return camino;
        }
        for (const Tablero& s : n.t.sucesores()) {
            int g = n.g + 1;
            auto it = mejorG.find(s.clave());
            if (it != mejorG.end() && it->second <= g) continue;
            mejorG[s.clave()] = g;
            nodos.push_back({s, g, idx});
            abierta.push({g + manhattan(s, meta), (int)nodos.size() - 1});
        }
    }
    return camino;
}
