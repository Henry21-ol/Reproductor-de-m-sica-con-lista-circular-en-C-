#include <iostream>
#include <string>
#include <windows.h>
#include <conio.h>

using namespace std;

class Cancion {

public:

    string nombre;
    string artista;
    float duracion;

    Cancion* siguiente;
    Cancion* anterior;

    Cancion(string n, string a, float d) {

        nombre = n;
        artista = a;
        duracion = d;

        siguiente = NULL;
        anterior = NULL;
    }
};

class Playlist {

private:

    Cancion* primero;
    Cancion* actual;
    int totalCanciones;

public:

    Playlist() {

        primero = NULL;
        actual = NULL;
        totalCanciones = 0;
    }

    void encabezado(string titulo) {

        cout << "+----------------------------------------------+" << endl;
        cout << "¦" << titulo;

        int espacios = 44 - titulo.length();

        for (int i = 0; i < espacios; i++) {
            cout << " ";
        }

        cout << "¦" << endl;
        cout << "+----------------------------------------------+" << endl;
    }

    void agregarCancion() {

        string nombre;
        string artista;
        float duracion;

        cin.ignore();

        system("cls");

        encabezado("        AGREGAR CANCION");

        cout << "\nNombre de la cancion : ";
        getline(cin, nombre);

        cout << "Artista             : ";
        getline(cin, artista);

        cout << "Duracion (minutos)  : ";
        cin >> duracion;

        Cancion* nueva = new Cancion(nombre, artista, duracion);

        if (primero == NULL) {

            primero = nueva;

            primero->siguiente = primero;
            primero->anterior = primero;

            actual = primero;

        } else {

            Cancion* ultimo = primero->anterior;

            ultimo->siguiente = nueva;

            nueva->anterior = ultimo;

            nueva->siguiente = primero;

            primero->anterior = nueva;
        }

        totalCanciones++;

        cout << "\n? Cancion agregada correctamente.";
        Sleep(1500);
    }

    void mostrarListaCompleta() {

        if (primero == NULL) {

            system("cls");

            encabezado("       LISTA VACIA");

            cout << "\nNo hay canciones registradas.";
            Sleep(1500);
            return;
        }

        system("cls");

        encabezado("      PLAYLIST COMPLETA");

        Cancion* aux = primero;

        int contador = 1;

        do {

            cout << "\n--------------------------------------" << endl;
            cout << "?? Cancion #" << contador << endl;
            cout << "--------------------------------------" << endl;

            cout << "Nombre   : " << aux->nombre << endl;
            cout << "Artista  : " << aux->artista << endl;
            cout << "Duracion : " << aux->duracion << " min" << endl;

            aux = aux->siguiente;

            contador++;

        } while (aux != primero);

        cout << "\n--------------------------------------" << endl;
        cout << "Total de canciones: " << totalCanciones << endl;

        cout << "\n\nPresione ENTER para volver...";
        cin.ignore();
        cin.get();
    }

    void mostrarCancionActual() {

        cout << "\n+----------------------------------------------+" << endl;
        cout << "¦              ? REPRODUCIENDO ?              ¦" << endl;
        cout << "+----------------------------------------------+" << endl;

        cout << "\n?? Nombre   : " << actual->nombre << endl;
        cout << "?? Artista  : " << actual->artista << endl;
        cout << "? Duracion : " << actual->duracion << " min" << endl;

        cout << "\n-------- CONTROLES --------" << endl;
        cout << "? Flecha Derecha  = Siguiente" << endl;
        cout << "? Flecha Izquierda = Anterior" << endl;
        cout << "ESC = Regresar al menu" << endl;
    }

    void reproducirPlaylist() {

        if (primero == NULL) {

            system("cls");

            encabezado("       NO HAY CANCIONES");

            cout << "\nAgregue canciones primero.";
            Sleep(1500);
            return;
        }

        actual = primero;

        int tecla;

        do {

            system("cls");

            encabezado("      REPRODUCTOR MUSICAL");

            mostrarCancionActual();

            tecla = getch();

            if (tecla == 0 || tecla == 224) {

                tecla = getch();

                if (tecla == 77) {

                    actual = actual->siguiente;
                }

                if (tecla == 75) {

                    actual = actual->anterior;
                }
            }

        } while (tecla != 27);
    }

    void buscarCancion() {

        if (primero == NULL) {

            cout << "\nNo hay canciones.";
            Sleep(1500);
            return;
        }

        cin.ignore();

        string buscada;

        system("cls");

        encabezado("        BUSCAR CANCION");

        cout << "\nIngrese nombre de la cancion: ";
        getline(cin, buscada);

        Cancion* aux = primero;

        bool encontrada = false;

        do {

            if (aux->nombre == buscada) {

                cout << "\n--------------------------------------" << endl;
                cout << "?? Cancion encontrada" << endl;
                cout << "--------------------------------------" << endl;

                cout << "Nombre   : " << aux->nombre << endl;
                cout << "Artista  : " << aux->artista << endl;
                cout << "Duracion : " << aux->duracion << " min" << endl;

                encontrada = true;
                break;
            }

            aux = aux->siguiente;

        } while (aux != primero);

        if (!encontrada) {

            cout << "\n? Cancion no encontrada.";
        }

        cout << "\n\nPresione ENTER para continuar...";
        cin.get();
    }
};

int main() {

    Playlist playlist;

    int opcion;

    do {

        system("cls");

        cout << "+----------------------------------------------+" << endl;
        cout << "¦          REPRODUCTOR DE MUSICA              ¦" << endl;
        cout << "+----------------------------------------------+" << endl;

        cout << "\n1. Agregar cancion";
        cout << "\n2. Mostrar playlist";
        cout << "\n3. Reproducir playlist";
        cout << "\n4. Buscar cancion";
        cout << "\n5. Salir";

        cout << "\n\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {

            case 1:
                playlist.agregarCancion();
                break;

            case 2:
                playlist.mostrarListaCompleta();
                break;

            case 3:
                playlist.reproducirPlaylist();
                break;

            case 4:
                playlist.buscarCancion();
                break;

            case 5:

                system("cls");

                cout << "\n?? Gracias por usar el reproductor ??" << endl;
                break;

            default:

                cout << "\n? Opcion invalida.";
                Sleep(1000);
        }

    } while(opcion != 5);

    return 0;
}
