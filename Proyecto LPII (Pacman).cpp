#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <string>
#include <sstream>
using namespace std;

const int MAXNIVELES=5;
const int MAXJUGADORES=50;
string ganadores[MAXJUGADORES];
int totalGanadores=0;
void gotoxy(int x, int y){
    COORD coord;
    coord.X =y; 
    coord.Y =x; 
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void cambiarColor(int color){ 
SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color); }
void limpiar(){ 
system("cls"); }

void imprimirCentrado(const string& texto, int extra= 0){
    int ancho=80;
    int espacios=(ancho-(int)texto.size()-extra)/2;
    if(espacios< 0) espacios = 0;
    for(int i= 0; i < espacios; i++) cout << " ";
    cout << texto << endl;
}

bool Tecla(){ return _kbhit(); }
char leerTecla(){ return _getch(); }

/*(Victoria/Derrota)*/
void derrota(){
    string texto= "YOU LOSE!";
    int tamanio= 5;
    for(int i= 0; i< 3; i++){
        limpiar();
        int color =(i% 2 == 0)? 12:7;
        cambiarColor(color);
        imprimirCentrado(texto, tamanio); 
        Sleep(2000/3); 
        tamanio++; 
    }
    cambiarColor(7); 
}
void nivelSuperado(int nivel){
    ostringstream oss;
    oss << "Nivel " <<nivel<<" superado";
    string texto = oss.str();

    for(int i = 0; i < 3; i++){
        limpiar();
        cambiarColor((i%2 == 0)? 10 :7);
        imprimirCentrado(texto, 5);
        Sleep(1000);
    }

    cambiarColor(7);
}
void victoria(){
    limpiar();
    cambiarColor(10);
    imprimirCentrado("YOU WIN!", 5);
    cambiarColor(7);
    Sleep(2000);
}

//Fantasma
string colorFantasma(){
    string colores[5] = {"rojo","blanco","verde","amarillo","naranja"};
    return colores[rand() % 5];
}
int colorNombre(const string& c){
    if(c=="rojo") return 12;
    if(c== "blanco") return 7;
    if(c=="verde") return 10;
    if(c=="amarillo") return 14;
    if(c== "naranja") return 6;
    return 7;
}

//Laberinto
bool muro(char c){ return c== '#'; }
bool libre(char c){ return c== ' ' || c== 'E'; }

void generarLaberinto(int nivel, int filas, int columnas, char mapa[][120],
                      int& jugadorX, int& jugadorY, int& fantasmaX, int& fantasmaY, int& metaX, int& metaY){
    for(int i=0;i<filas;i++){
        for(int j=0;j<columnas;j++){
            bool borde= (i==0 || j==0 || i==filas-1 || j==columnas-1);
            bool obst= false;
            if(!borde){
                if(nivel==1) obst=(i%4==0 && j%8==0);
                else if(nivel==2) obst=(i%4==0 && j%6==0);
                else if(nivel==3) obst=(i%6==0 && j%4==0);
                else if(nivel==4) obst=(i%4==0 && j%8==0);
                else obst=(i%2==0 && j%8==0);
            }
            mapa[i][j]= (borde||obst)?'#':' ';
        }
    }

    /*Posicion jugador*/
    jugadorX= 1; jugadorY = 1;
    fantasmaX= filas - 2; fantasmaY = columnas - 3;

    //Meta
    metaX = 1; metaY = 1;
    for(int i = filas - 2; i > 0; i--){
        if(mapa[i][columnas - 2] == ' '){
            metaX = i;
            metaY = columnas- 2;
            break;
        }
    }
    mapa[metaX][metaY]='E';

    for(int i= metaX; i< filas - 1; i++){
        mapa[i][columnas- 2] = ' ';
    }
    for(int j= metaY; j < columnas - 1; j++){
        mapa[metaX][j]=' ';
    }
  
    mapa[metaX][metaY]='E';
}

void dibujarLaberinto(int nivel, int filas, int columnas, char mapa[][120]){
    int colorObstaculo;
    if(nivel== 1) colorObstaculo = 9; else if(nivel == 2) colorObstaculo = 13;
    else if(nivel== 3) colorObstaculo = 11; else if(nivel == 4) colorObstaculo = 8; else colorObstaculo = 14;

    for(int i= 0; i< filas; i++){
        for(int j = 0; j < columnas; j++){
            if(mapa[i][j] == '#'){ cambiarColor(colorObstaculo); cout << "#"; cambiarColor(7); }
            else if(mapa[i][j] == 'E'){ cambiarColor(10); cout << "E"; cambiarColor(7); }
            else cout << mapa[i][j];
        }
        cout << endl;
    }
}

/*Movimiento del personaje*/
void moverJugador(char tecla, int& x, int& y, int filas, int columnas, char mapa[][120], bool& choco){
    int nx=x, ny=y;
    if(tecla=='w'||tecla=='W') nx--;
    else if(tecla=='s'||tecla =='S') nx++;
    else if(tecla=='a'||tecla== 'A') ny--;
    else if(tecla=='d'||tecla== 'D') ny++;
    if(nx<0||ny<0 ||nx>= filas||ny>= columnas) return;
    if(muro(mapa[nx][ny])) choco = true;
    else { x = nx; y = ny; }
}
/*Movimiendo del fantasma*/
void moverFantasma(int& fx, int& fy, int jx, int jy, int filas, int columnas, char mapa[][120]){
    
    if(jx < fx && !muro(mapa[fx - 1][fy])) fx--;
    else if(jx > fx && !muro(mapa[fx + 1][fy])) fx++;
    if(jy < fy && !muro(mapa[fx][fy-1])) fy--;
    else if(jy > fy && !muro(mapa[fx][fy + 1])) fy++;
}

/*Ordenar ganadores*/
void ordenAlfabetico(string a[], int n){
    for(int i= 0; i< n- 1; i++){
        for(int j= 0; j< n- i - 1; j++){
            if(a[j]> a[j + 1]) swap(a[j], a[j + 1]);
        }
    }
}
void ordenLongitud(string a[], int n){
    for(int i= 1; i < n; i++){
        string key = a[i];
        int j = i - 1;
        while(j >= 0 && a[j].size() > key.size()){
            a[j + 1] = a[j];
            j--;
        }
        a[j+1]= key;
    }
}
void mostrarGanadores(){
    if(totalGanadores== 0){ cout << "\nNo hay ganadores"; return; }

    cout << "\nGanadores (A-Z)"<<endl;
    ordenAlfabetico(ganadores, totalGanadores);
    for(int i= 0; i < totalGanadores; i++) cout<< ganadores[i] << endl;

    cout << "\nGanadores (longitud)"<<endl;
    ordenLongitud(ganadores, totalGanadores);
    for(int i = 0; i< totalGanadores; i++) cout<< ganadores[i] << endl;
}

//Niveles
bool jugarNivel(int nivel, const string& nombre){
    int filas=10 + nivel * 2;
    int columnas=18 + nivel * 4;
    if(columnas >120) columnas= 120;

    static char mapa[60][120];
    int jugadorX, jugadorY, fantasmaX, fantasmaY, metaX, metaY;
    generarLaberinto(nivel, filas, columnas, mapa, jugadorX, jugadorY, fantasmaX, fantasmaY, metaX, metaY);

    limpiar();
    dibujarLaberinto(nivel, filas, columnas, mapa);

    string colorF= colorFantasma();
    int colorFantasma= colorNombre(colorF);
    bool choco=false;
    int contador= 0;

    int velocidadFantasmaMs= 600-nivel*80;
    if(velocidadFantasmaMs < 200) velocidadFantasmaMs = 200;
    //Juego

    while(true){
        
        gotoxy(jugadorX, jugadorY); cambiarColor(15);
		cout<<"@"; cambiarColor(7);
        if(Tecla()){
            char t=leerTecla();
            int viejoX=jugadorX,viejoY=jugadorY;
            moverJugador(t, jugadorX, jugadorY, filas, columnas, mapa, choco);
            if(choco){ derrota(); return false; }

            gotoxy(viejoX, viejoY);
            if(viejoX == metaX && viejoY == metaY){ cambiarColor(10); cout << "E"; cambiarColor(7); }
            else { cout << " "; }

            gotoxy(jugadorX, jugadorY); cambiarColor(15); cout << "@"; cambiarColor(7);
        }

        int pasos= max(1, velocidadFantasmaMs / 80);
        if(contador % pasos== 0){
            gotoxy(fantasmaX, fantasmaY);
            if(fantasmaX== metaX && fantasmaY == metaY){ cambiarColor(10); cout << "E"; cambiarColor(7); }
            else { cout << " "; }
            moverFantasma(fantasmaX, fantasmaY, jugadorX, jugadorY, filas, columnas, mapa);
            gotoxy(fantasmaX, fantasmaY); cambiarColor(colorFantasma); cout << "O"; cambiarColor(7);
        }

        if(jugadorX==fantasmaX && jugadorY== fantasmaY){ derrota(); return false; }
        if(jugadorX==metaX && jugadorY== metaY){ nivelSuperado(nivel); return true; }

        Sleep(80);
        contador++;
    }
}

/*juego rpincipal*/
void jugar(const string& nombre){
    for(int nivel =1; nivel<= MAXNIVELES; nivel++){
        if(!jugarNivel(nivel, nombre)) return;
    }
    victoria();
    if(totalGanadores< MAXJUGADORES) ganadores[totalGanadores++] = nombre;
}

int main(){
    srand((unsigned)time(0));
    string nombre;
    char op;
    do{
        cout << "Ingrese su nombre: ";
        cin >> nombre;
        jugar(nombre);
        cout << "\n¿Desea jugar otra vez? (s/n): ";
        cin >> op;
    }while(op=='s'||op=='S');

    limpiar();
    mostrarGanadores();
    return 0;
}