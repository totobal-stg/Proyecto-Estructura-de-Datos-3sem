#pragma once
#include <algorithm>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

struct Registro { std::string alias; int puntos; std::string fecha; };

// Archivo de texto "puntuaciones.txt" con líneas: alias;puntos;fecha
class Puntuaciones {
public:
    // Lee todos los registros (ignora líneas dañadas).
    static std::vector<Registro> cargar() {
        std::vector<Registro> lista;
        std::ifstream archivo("puntuaciones.txt");
        std::string linea;
        while (std::getline(archivo, linea)) {
            std::istringstream ss(linea);
            std::string alias, puntos, fecha;
            if (getline(ss, alias, ';') && getline(ss, puntos, ';') && getline(ss, fecha)) {
                try { lista.push_back({alias, std::stoi(puntos), fecha}); } catch (...) {}
            }
        }
        return lista;
    }

    // Suma puntos al alias (o lo crea) y guarda el archivo ordenado de mayor a menor.
    static void registrar(std::string alias, int puntos) {
        std::replace(alias.begin(), alias.end(), ';', '_');
        char fecha[16];
        std::time_t t = std::time(nullptr);
        std::strftime(fecha, sizeof fecha, "%Y-%m-%d", std::localtime(&t));

        std::vector<Registro> lista = cargar();
        auto it = std::find_if(lista.begin(), lista.end(), [&](const Registro& r) { return r.alias == alias; });
        if (it != lista.end()) { it->puntos += puntos; it->fecha = fecha; }
        else lista.push_back({alias, puntos, fecha});

        std::sort(lista.begin(), lista.end(), [](const Registro& a, const Registro& b) { return a.puntos > b.puntos; });
        std::ofstream archivo("puntuaciones.txt");
        for (const Registro& r : lista) archivo << r.alias << ';' << r.puntos << ';' << r.fecha << '\n';
    }
};
