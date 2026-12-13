// CS-300 Proyecto Final sistema de asesoria de cursos de ABCU

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

// Representa un curso del catalogo de Ciencias de la Computacion
struct Curso {
    std::string numero;
    std::string titulo;
    std::vector<std::string> prerrequisitos;
};

// Nodo para la resolucion de colisiones por encadenamiento
struct NodoHash {
    Curso curso;
    NodoHash* siguiente;

    NodoHash(const Curso& c) : curso(c), siguiente(nullptr) {}
};

// Tabla hash con encadenamiento, clave = numero de curso
class TablaHash {
private:
    // Capacidad prima para reducir colisiones al distribuir las claves
    static const int CAPACIDAD = 101;
    NodoHash* cubetas[CAPACIDAD];
    int totalCursos;

    // Convierte la clave en indice sumando los codigos ASCII de sus caracteres
    int calcularIndice(const std::string& clave) const {
        unsigned long suma = 0;
        for (char caracter : clave) {
            suma += static_cast<unsigned char>(caracter);
        }
        return static_cast<int>(suma % CAPACIDAD);
    }

public:
    TablaHash() : totalCursos(0) {
        for (int i = 0; i < CAPACIDAD; ++i) {
            cubetas[i] = nullptr;
        }
    }

    // Libera los nodos creados al destruir la tabla
    ~TablaHash() {
        limpiar();
    }

    // Constructor de copia con copia profunda para evitar doble liberacion
    TablaHash(const TablaHash& otra) : totalCursos(0) {
        for (int i = 0; i < CAPACIDAD; ++i) {
            cubetas[i] = nullptr;
        }
        copiarDesde(otra);
    }

    // Asignacion con copia profunda para evitar doble liberacion
    TablaHash& operator=(const TablaHash& otra) {
        if (this != &otra) {
            limpiar();
            copiarDesde(otra);
        }
        return *this;
    }

private:
    // Elimina todos los nodos de las cubetas
    void limpiar() {
        for (int i = 0; i < CAPACIDAD; ++i) {
            NodoHash* actual = cubetas[i];
            while (actual != nullptr) {
                NodoHash* temporal = actual;
                actual = actual->siguiente;
                delete temporal;
            }
            cubetas[i] = nullptr;
        }
        totalCursos = 0;
    }

    // Copia los cursos de otra tabla recorriendo sus cubetas
    void copiarDesde(const TablaHash& otra) {
        for (int i = 0; i < CAPACIDAD; ++i) {
            NodoHash* actual = otra.cubetas[i];
            while (actual != nullptr) {
                insertar(actual->curso);
                actual = actual->siguiente;
            }
        }
    }

public:

    // Inserta un curso usando su numero como clave
    void insertar(const Curso& curso) {
        int indice = calcularIndice(curso.numero);
        NodoHash* nodoNuevo = new NodoHash(curso);
        // Insercion al inicio de la lista: O(1), el nuevo nodo queda
        // como cabeza de la cubeta
        nodoNuevo->siguiente = cubetas[indice];
        cubetas[indice] = nodoNuevo;
        ++totalCursos;
    }

    // Devuelve el curso con el numero indicado o nullptr si no existe
    const Curso* obtener(const std::string& numero) const {
        int indice = calcularIndice(numero);
        NodoHash* actual = cubetas[indice];
        while (actual != nullptr) {
            if (actual->curso.numero == numero) {
                return &actual->curso;
            }
            actual = actual->siguiente;
        }
        return nullptr;
    }

    // Extrae todas las claves para poder ordenarlas y mostrar la lista
    std::vector<std::string> obtenerClaves() const {
        std::vector<std::string> claves;
        for (int i = 0; i < CAPACIDAD; ++i) {
            NodoHash* actual = cubetas[i];
            while (actual != nullptr) {
                claves.push_back(actual->curso.numero);
                actual = actual->siguiente;
            }
        }
        return claves;
    }

    int tamanio() const {
        return totalCursos;
    }
};

// Quita espacios al inicio y al final de la cadena
std::string quitarEspacios(const std::string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) {
        return "";
    }
    size_t fin = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fin - inicio + 1);
}

// Divide la linea en campos usando la coma como separador
std::vector<std::string> dividir(const std::string& linea, char separador) {
    std::vector<std::string> campos;
    std::string campo;
    for (char caracter : linea) {
        if (caracter == separador) {
            // Guarda el campo que termina en este separador
            campos.push_back(campo);
            campo.clear();
        } else {
            campo += caracter;
        }
    }
    // Agregar el ultimo campo, que no termina en separador
    campos.push_back(campo);
    return campos;
}

// Convierte la cadena a mayusculas para comparaciones sin distincion
std::string aMayusculas(const std::string& texto) {
    std::string resultado = texto;
    std::transform(resultado.begin(), resultado.end(), resultado.begin(),
                   // Cast a unsigned char para evitar comportamiento
                   // indefinido con caracteres extendidos
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return resultado;
}

// Carga el archivo, valida formato, duplicados y prerrequisitos, y llena la tabla hash.
// Devuelve verdadero solo si el archivo completo es valido.
bool cargarCursos(const std::string& rutaArchivo, TablaHash& tabla) {
    std::ifstream flujoArchivo(rutaArchivo);
    if (!flujoArchivo.is_open()) {
        std::cout << "Error: no se pudo abrir el archivo \"" << rutaArchivo << "\".\n";
        return false;
    }

    std::vector<Curso> cursosTemporales;
    std::string linea;

    // Primera pasada: leer, validar formato y crear los objetos Curso
    while (std::getline(flujoArchivo, linea)) {
        linea = quitarEspacios(linea);
        if (linea.empty()) {
            continue; // Ignorar lineas vacias o solo con espacios
        }

        std::vector<std::string> campos = dividir(linea, ',');
        // Guardar las claves en mayusculas para que archivo y busquedas usen
        // la misma representacion
        std::string numero = aMayusculas(quitarEspacios(campos[0]));

        if (campos.size() < 2 || numero.empty() || quitarEspacios(campos[1]).empty()) {
            std::cout << "Error de formato: la linea \"" << linea
                      << "\" debe tener al menos numero y titulo.\n";
            return false;
        }

        // Una clave duplicada generaria repeticiones y busquedas ambiguas
        for (const Curso& registrado : cursosTemporales) {
            if (registrado.numero == numero) {
                std::cout << "Error: el curso " << numero
                          << " aparece mas de una vez en el archivo.\n";
                return false;
            }
        }

        Curso nuevoCurso;
        nuevoCurso.numero = numero;
        nuevoCurso.titulo = quitarEspacios(campos[1]);
        for (size_t i = 2; i < campos.size(); ++i) {
            std::string prereq = quitarEspacios(campos[i]);
            if (!prereq.empty()) {
                nuevoCurso.prerrequisitos.push_back(aMayusculas(prereq));
            }
        }
        cursosTemporales.push_back(nuevoCurso);
    }
    flujoArchivo.close();

    if (cursosTemporales.empty()) {
        std::cout << "Error: el archivo esta vacio.\n";
        return false;
    }

    // Segunda pasada: cada prerrequisito debe existir como curso del archivo
    for (const Curso& curso : cursosTemporales) {
        for (const std::string& prereq : curso.prerrequisitos) {
            bool existe = false;
            for (const Curso& registrado : cursosTemporales) {
                if (registrado.numero == prereq) {
                    existe = true;
                    break;
                }
            }
            if (!existe) {
                std::cout << "Error: el prerrequisito " << prereq << " del curso "
                          << curso.numero << " no existe como curso en el archivo.\n";
                return false;
            }
        }
    }

    // Archivo valido: insertar todos los cursos en la tabla hash
    for (const Curso& curso : cursosTemporales) {
        tabla.insertar(curso);
    }

    std::cout << "Carga exitosa de " << tabla.tamanio() << " cursos.\n";
    return true;
}

// Imprime los cursos en orden alfanumerico de menor a mayor
void imprimirListaOrdenada(const TablaHash& tabla) {
    std::vector<std::string> numeros = tabla.obtenerClaves();
    // Orden alfabetico de las claves: la tabla hash no mantiene orden
    std::sort(numeros.begin(), numeros.end());

    std::cout << "\nListado de cursos:\n";
    for (const std::string& numero : numeros) {
        const Curso* curso = tabla.obtener(numero);
        std::cout << curso->numero << ", " << curso->titulo << "\n";
    }
}

// Imprime el titulo de un curso y sus prerrequisitos con numero y titulo
void imprimirInformacionCurso(const TablaHash& tabla, const std::string& numeroBuscado) {
    std::string numero = aMayusculas(quitarEspacios(numeroBuscado));
    const Curso* curso = tabla.obtener(numero);

    if (curso == nullptr) {
        std::cout << "El curso " << numero << " no se encontro en el catalogo.\n";
        return;
    }

    std::cout << curso->numero << ", " << curso->titulo << "\n";
    if (curso->prerrequisitos.empty()) {
        std::cout << "Prerrequisitos: ninguno\n";
    } else {
        std::cout << "Prerrequisitos:\n";
        for (const std::string& prereq : curso->prerrequisitos) {
            const Curso* cursoReq = tabla.obtener(prereq);
            if (cursoReq != nullptr) {
                std::cout << "  " << cursoReq->numero << ", " << cursoReq->titulo << "\n";
            }
        }
    }
}

int main() {
    TablaHash tabla;
    bool cargado = false;
    std::string entrada;
    int opcion = 0;

    std::cout << "Bienvenido al sistema de asesoria de cursos de ABCU.\n";

    while (opcion != 9) {
        std::cout << "\nMenu:\n";
        std::cout << "  1. Cargar los datos del archivo\n";
        std::cout << "  2. Imprimir lista de cursos\n";
        std::cout << "  3. Imprimir un curso\n";
        std::cout << "  9. Salir\n";
        std::cout << "Seleccione una opcion: ";

        std::getline(std::cin, entrada);

        // Validar que toda la entrada sea numerica; stoi por si solo acepta
        // prefijos validos como "1abc" o "2.5"
        std::string textoOpcion = quitarEspacios(entrada);
        size_t caracteresLeidos = 0;
        try {
            opcion = std::stoi(textoOpcion, &caracteresLeidos);
            if (caracteresLeidos != textoOpcion.size()) {
                opcion = -1;
            }
        } catch (...) {
            // Entrada no numerica: se marca como invalida (-1) y cae en
            // el caso por defecto del menu
            opcion = -1;
        }

        // Las opciones 2 y 3 requieren que los datos ya esten cargados
        if ((opcion == 2 || opcion == 3) && !cargado) {
            std::cout << "Primero cargue los datos con la opcion 1.\n";
            continue;
        }

        switch (opcion) {
            case 1: {
                std::cout << "Ingrese el nombre del archivo de datos: ";
                std::string nombreArchivo;
                std::getline(std::cin, nombreArchivo);
                nombreArchivo = quitarEspacios(nombreArchivo);
                if (nombreArchivo.empty()) {
                    std::cout << "Error: el nombre del archivo no puede estar vacio.\n";
                } else {
                    TablaHash tablaNueva;
                    bool cargaExitosa = cargarCursos(nombreArchivo, tablaNueva);
                    if (cargaExitosa) {
                        // Reemplazar solo si la carga fue exitosa. Si falla una
                        // recarga, los datos anteriores siguen disponibles
                        tabla = tablaNueva;
                        cargado = true;
                    }
                }
                break;
            }
            case 2:
                imprimirListaOrdenada(tabla);
                break;
            case 3: {
                std::cout << "Ingrese el numero del curso: ";
                std::string numeroBuscado;
                std::getline(std::cin, numeroBuscado);
                imprimirInformacionCurso(tabla, numeroBuscado);
                break;
            }
            case 9:
                std::cout << "Fin del programa.\n";
                break;
            default:
                std::cout << "Opcion no valida, intente de nuevo.\n";
                break;
        }
    }

    return 0;
}
