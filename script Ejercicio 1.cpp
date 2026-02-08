/**
 * UNIVERSIDAD NACIONAL DEL CHIMBORAZO
 * Materia: Programacion
 * Actividad: Matrices y Estructuras
 * Descripcion: Gestion de peliculas con structs y matrices.
 * Autores: Cristian Alvear, Herman Espinosa.
 * Fecha: 8 de febrero del 2026
 */

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// Estructura de la pelicula
struct Pelicula {
    string titulo;
    int anio;
    float calificacion;
    double ingresos;
    char clasificacion;
    int duracion;
    string genero;

    // Metodo simple para mostrar estrellas
    string obtenerEstrellas() const {
        int n = (int)calificacion;
        if (n > 10) n = 10;
        string s = "";
        for(int i = 0; i < n; i++) {
            s += "*";
        }
        return s;
    }
};

// Matriz de peliculas (vector de vectores)
typedef vector<vector<Pelicula>> MatrizPeliculas;

// Prototipos
void menu();
void cargarDatos(MatrizPeliculas &m);
void verMatriz(const MatrizPeliculas &m);
void insertar(MatrizPeliculas &m);
void modificar(MatrizPeliculas &m);
void eliminar(MatrizPeliculas &m);
void ordenar(MatrizPeliculas &m);
void buscarMayor(const MatrizPeliculas &m);
void promedio(const MatrizPeliculas &m);
void buscarNombre(const MatrizPeliculas &m);
void recomendar(const MatrizPeliculas &m);

// Utilidad para leer numeros
template <typename T>
T leer(string msj) {
    T val;
    while (true) {
        cout << msj;
        cin >> val;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error de entrada.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
    }
}

string leerTexto(string msj) {
    string t;
    cout << msj;
    getline(cin, t);
    return t;
}

int main() {
    MatrizPeliculas datos(3);
    cargarDatos(datos);

    int op;
    do {
        menu();
        op = leer<int>("Opcion: ");

        switch (op) {
            case 1: cargarDatos(datos); break;
            case 2: verMatriz(datos); break;
            case 3: insertar(datos); break;
            case 4: modificar(datos); break;
            case 5: eliminar(datos); break;
            case 6: ordenar(datos); break;
            case 7: buscarMayor(datos); break;
            case 8: promedio(datos); break;
            case 9: buscarNombre(datos); break;
            case 10: recomendar(datos); break;
            case 0: cout << "Fin del programa.\n"; break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (op != 0);

    return 0;
}

void menu() {
    cout << "\nMENU PRINCIPAL\n";
    cout << "1. Cargar datos base\n";
    cout << "2. Mostrar matriz\n";
    cout << "3. Insertar registro\n";
    cout << "4. Modificar registro\n";
    cout << "5. Eliminar registro\n";
    cout << "6. Ordenar fila\n";
    cout << "7. Buscar mayor rating\n";
    cout << "8. Promedio duracion\n";
    cout << "9. Buscar por nombre\n";
    cout << "10. Recomendar (Extra)\n";
    cout << "0. Salir\n";
}

void cargarDatos(MatrizPeliculas &matriz) {
    for(auto &f : matriz) f.clear();

    // Datos cargados desde el archivo movies_dataset_sample.csv
    matriz[0].push_back({"Spider-Man: No Way Home", 2002, 6.9f, 101.5, 'G', 88, "Romance"});
    matriz[1].push_back({"Joker", 1962, 8.1f, 2468.7, 'P', 84, "Romance"});
    matriz[2].push_back({"Parasite", 2003, 6.0f, 1057.4, 'P', 178, "Sci-Fi"});
    matriz[0].push_back({"Frozen", 1956, 6.6f, 2396.0, 'P', 145, "Horror"});
    matriz[1].push_back({"Pathaan", 2002, 4.6f, 1487.9, 'G', 95, "Horror"});
    matriz[2].push_back({"Joker 2", 2018, 4.4f, 2343.1, 'P', 141, "Fantasy"});
    matriz[0].push_back({"Gladiator", 2013, 6.0f, 1956.4, 'G', 104, "Comedy"});
    matriz[1].push_back({"Joker 3", 2000, 9.3f, 2464.5, 'R', 116, "Action"});
    matriz[2].push_back({"3 Idiots", 1950, 5.3f, 1185.6, 'P', 96, "Comedy"});
    matriz[0].push_back({"Spider-Man 2", 2011, 7.1f, 1276.8, 'P', 97, "Biography"});
    matriz[1].push_back({"3 Idiots 2", 2012, 7.2f, 1216.1, 'P', 124, "Thriller"});
    matriz[2].push_back({"Avatar", 2000, 7.3f, 2289.3, 'P', 132, "Biography"});
    matriz[0].push_back({"Avengers: Endgame", 2022, 8.6f, 2108.8, 'P', 124, "Romance"});
    matriz[1].push_back({"The Matrix", 2025, 5.7f, 105.0, 'P', 130, "Thriller"});
    matriz[2].push_back({"RRR", 1991, 8.0f, 2044.6, 'G', 100, "Adventure"});

    cout << "Datos cargados.\n";
}

void verMatriz(const MatrizPeliculas &matriz) {
    cout << left << setw(4) << "F" << setw(20) << "Titulo" << setw(6) << "Anio" << setw(6) << "Calif" << setw(10) << "Ingreso" << setw(10) << "Calif*" << endl;
    for (size_t i = 0; i < matriz.size(); ++i) {
        for (const auto& p : matriz[i]) {
            cout << left << setw(4) << i 
                 << setw(20) << p.titulo.substr(0, 19) 
                 << setw(6) << p.anio 
                 << setw(6) << p.calificacion 
                 << setw(10) << p.ingresos 
                 << setw(10) << p.obtenerEstrellas() << endl;
        }
    }
}

void insertar(MatrizPeliculas &matriz) {
    int f = leer<int>("Fila (0-2): ");
    if (f < 0 || f >= matriz.size()) { cout << "Fila invalida.\n"; return; }

    Pelicula p;
    p.titulo = leerTexto("Titulo: ");
    p.anio = leer<int>("Anio: ");
    p.calificacion = leer<float>("Calif: ");
    p.ingresos = leer<double>("Ingresos: ");
    char c = leer<char>("Clasif (G/P/R): ");
    p.clasificacion = c;
    p.duracion = leer<int>("Duracion: ");
    p.genero = leerTexto("Genero: ");

    matriz[f].push_back(p);
    cout << "Insertado.\n";
}

void modificar(MatrizPeliculas &matriz) {
    int f = leer<int>("Fila: ");
    if (f < 0 || f >= matriz.size()) return;
    
    int idx = leer<int>("Indice: ");
    if (idx < 0 || idx >= matriz[f].size()) return;

    cout << "Modificando " << matriz[f][idx].titulo << endl;
    matriz[f][idx].calificacion = leer<float>("Nueva calif: ");
    matriz[f][idx].ingresos = leer<double>("Nuevos ingresos: ");
    cout << "Modificado.\n";
}

void eliminar(MatrizPeliculas &matriz) {
    string nom = leerTexto("Titulo a borrar: ");
    bool del = false;
    for (auto &f : matriz) {
        for (auto it = f.begin(); it != f.end(); ) {
            if (it->titulo == nom) {
                it = f.erase(it);
                del = true;
            } else {
                ++it;
            }
        }
    }
    if (del) cout << "Eliminado.\n"; else cout << "No encontrado.\n";
}

void ordenar(MatrizPeliculas &matriz) {
    int f = leer<int>("Fila: ");
    if (f < 0 || f >= matriz.size()) return;
    int t = leer<int>("1.Asc 2.Desc: ");
    
    if (t == 1)
        sort(matriz[f].begin(), matriz[f].end(), [](const Pelicula &a, const Pelicula &b) { return a.anio < b.anio; });
    else
        sort(matriz[f].begin(), matriz[f].end(), [](const Pelicula &a, const Pelicula &b) { return a.anio > b.anio; });
    cout << "Ordenado.\n";
}

void buscarMayor(const MatrizPeliculas &matriz) {
    const Pelicula* m = nullptr;
    for (const auto &f : matriz) {
        for (const auto &p : f) {
            if (!m || p.calificacion > m->calificacion) m = &p;
        }
    }
    if (m) cout << "Mayor rating: " << m->titulo << " (" << m->calificacion << ")\n";
}

void promedio(const MatrizPeliculas &matriz) {
    double sum = 0;
    int n = 0;
    for (const auto &f : matriz) {
        for (const auto &p : f) {
            sum += p.duracion;
            n++;
        }
    }
    if (n > 0) cout << "Promedio duracion: " << sum/n << endl;
}

void buscarNombre(const MatrizPeliculas &matriz) {
    string b = leerTexto("Buscar: ");
    for (const auto &f : matriz) {
        for (const auto &p : f) {
            if (p.titulo.find(b) != string::npos)
                cout << p.titulo << " - " << p.anio << endl;
        }
    }
}

void recomendar(const MatrizPeliculas &matriz) {
    float umbral = leer<float>("Calif minima: ");
    for (const auto &f : matriz) {
        for (const auto &p : f) {
            if (p.calificacion >= umbral)
                cout << p.titulo << endl;
        }
    }
}