/******************************************************************************

Problema 2

*******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>   //Incluimos esta libreria para utilizar las funciones rand
#include <unistd.h> //Incluimos esta libreria para implementar la funcion "sleep" y que sea más legible la ejecución

#define N 5 //tamaño del tablero
#define tiempo 1 //Segundos de delay en la ejecucion de Recorrer

//Prototipos

//llena la matriz con valores aleatorios
void CrearTablero(char Tablero[N][N]);

//Crea una Entrada en una posicion aleatoria (rodeando los bordes) de la matriz y su vez guarda la posicion Inicial que tendra el jugador dentro del tablero
void CrearE(char Tablero[N][N], int *PosFila, int *PosColumna);

//Crea una Salida en una posicion aleatoria (rodeando los bordes) de la matriz
void CrearS(char Tablero[N][N]);

//imprime la matriz resultante
void MostrarTablero(char Tablero[N][N]);

//Recorre el tablero de manera recursiva siempre y cuando sea posible (No modifica el tablero)
int Recorrer(char Tablero[N][N], int PosFila, int PosColumna);

//Imprime por pantalla el Tablero mostrando la posicion del jugador con una "P" y el camino que realizo con una "X"
void MostrarRecorrido(char Tablero[N][N], int PosFila, int PosColumna);

//EsSalida es una funcion compuesta por SalidaH y SalidaV. Comprueba que en las posiciones adyacentes al jugador sea o no la Salida
int SalidaH(char Tablero[N][N], int PosFila, int PosColumna);
int SalidaV(char Tablero[N][N], int PosFila, int PosColumna);
int EsSalida(char Tablero[N][N], int PosFila, int PosColumna);

//Copia los elementos de un Tablero1 en un Tablero2
void CopiarTablero(char Tablero1[N][N], char Tablero2[N][N]);

//Imprime por pantalla un menu
void menu();

int main() {
	srand(time(NULL));
	char Tablero[N][N];
	char Aux[N][N];
    int PosFila,PosColumna;  //Variables para guardar la posicion del jugador. (Se modificaran al llamar CrearE)
    int opcion;
    int ok = 0;     //Verificación de que un Tablero ha sido creado o no para recorrerlo
    printf("Seleccione lo que desea hacer:\n");
    do{
        menu();
        scanf("%d",&opcion);
        switch(opcion){
            case(1):
            CrearTablero(Tablero);
            CrearE(Tablero, &PosFila, &PosColumna);
            CrearS(Tablero);
            printf("El Tablero generado es el siguiente:\n");
            MostrarTablero(Tablero);
            ok = 1;
            break;
            case(2):
            if(ok == 1){
                CopiarTablero(Tablero,Aux);
                if(Recorrer(Tablero,PosFila,PosColumna) == 1){
                    printf("El jugador logró encontrar la Salida en este Tablero.\n");
                }else{
                    printf("El jugador no logró encontrar la Salida en este Tablero.\n");
                }
                CopiarTablero(Aux, Tablero);
                MostrarTablero(Tablero);
            }else{
                printf("---->Genere un Tablero primero (Opcion 1)<----\n");
            }
            break;
            case(3):
            printf("Finalizando...");
            break;
            default:
            printf("Valor incorrecto. Ingrese un número entre 1 y 3.\n");
            break;
        }
    }while(opcion != 3);
    
	return 0;
}

//Implementaciones

void CrearTablero(char Tablero[N][N]) {
	for (int i = 0; i < N; i++) {     //recorre la matriz para llenarla
		for (int j = 0; j < N; j++) {
			int random = rand() % 2;  //genera un random entre 0 y 1


			if(random==0) {           // Si es 0 inserto '-', sino '#'
				Tablero[i][j]= '-';
			}
			else {
				Tablero[i][j]= '#';
			}
		}
	}
}


void MostrarTablero(char Tablero[N][N]) {
   printf(" -");
    for(int i=0;i<N;i++){
        printf("---");
    }
    printf("\n");
	for (int i = 0; i < N; i++) {
	    printf("|");
		for (int j = 0; j < N; j++) {
			printf(" %c ", Tablero[i][j]);
		}
		printf(" |");
		printf("\n");
	}
	printf(" -");
    for(int i=0;i<N;i++){
        printf("---");
    }
    printf("\n");
}

void CrearE(char Tablero[N][N], int *PosFila, int *PosColumna) {
	*PosFila = rand() % N;
	*PosColumna = rand() % N;
	Tablero[*PosFila][*PosColumna] = 'E';
	

}

void CrearS(char Tablero[N][N]) {
	int filaS, columnaS;
	filaS = rand() % N;                             //Numero random para la Fila entre 0 y N-1
	if(filaS == 0 || filaS == N-1) {                //Si FilaS es 0 o N-1 la celda podra ser cualquiera entre 0 y N-1
		columnaS = rand() % N;
		while(Tablero[filaS][columnaS] == 'E') {    //Comprobar que no solape la Entrada en el tablero
			columnaS = rand() % N;
		}
		Tablero[filaS][columnaS] = 'S';
	} else {                                        //Si FilaS es mayor que 0 y menor que N-1 entonces la celda 
		columnaS = rand() % 2;                      //sera la izquierda o derecha (0 o N-1)
		if(columnaS == 0 && Tablero[filaS][columnaS] != 'E') {
			Tablero[filaS][columnaS] = 'S';
		} else {
			if(Tablero[filaS][N-1] != 'E') {
				Tablero[filaS][N-1] = 'S';
			} else {
				Tablero[filaS][0] = 'S';
			}

		}
	}
}

int Recorrer(char Tablero[N][N], int PosFila, int PosColumna){
        int res = 0;
        if (Tablero[PosFila][PosColumna] == '#' || Tablero[PosFila][PosColumna] == 'X'){
            res = 0;
        }
        else if(Tablero[PosFila][PosColumna] == 'S'){
            res = 1;
        }
        else{
            if(Tablero[PosFila][PosColumna] == '-'){
                Tablero[PosFila][PosColumna] = 'X';
            }
            
            // Comprobar antes de moverse si la Salida esta en un lugar adyacente al jugador (Y dentro de los limites del tablero)
            res = EsSalida(Tablero, PosFila,PosColumna);
            
            if((PosColumna-1>=0) && (Tablero[PosFila][PosColumna-1] != '#', 'E') && (res == 0)){   //Mover Izquierda (Fila, Columna-1)
                MostrarRecorrido(Tablero, PosFila, PosColumna-1);
                res = Recorrer(Tablero,PosFila,PosColumna-1);
            }
            if((PosFila-1>=0) && (Tablero[PosFila-1][PosColumna] != '#', 'E') && (res == 0)){     //Mover Arriba (Fila-1,Columna)
                MostrarRecorrido(Tablero, PosFila-1, PosColumna);
                res = Recorrer(Tablero,PosFila-1,PosColumna);
            }
            if((PosColumna+1<N) && (Tablero[PosFila][PosColumna+1] != '#', 'E') && (res == 0)){     //Mover Derecha (Fila,Columna+1)
                MostrarRecorrido(Tablero, PosFila, PosColumna+1);
                res = Recorrer(Tablero,PosFila,PosColumna+1);
            }
            if((PosFila+1<N) && (Tablero[PosFila+1][PosColumna] != '#', 'E') && (res == 0)){     //Mover Abajo (Fila+1,Columna)
                MostrarRecorrido(Tablero, PosFila+1, PosColumna);
                res = Recorrer(Tablero,PosFila+1,PosColumna);
            }
        }
    return res;
}
void MostrarRecorrido(char Tablero[N][N], int PosFila, int PosColumna){
    char aux = Tablero[PosFila][PosColumna];
    if(Tablero[PosFila][PosColumna] == '-'){
        Tablero[PosFila][PosColumna] = 'P';
        MostrarTablero(Tablero);
        Tablero[PosFila][PosColumna] = aux;
        printf("\n");
        sleep(tiempo);
    }
}
int SalidaH(char Tablero[N][N], int PosFila, int PosColumna){
    int res = 0;
    if(PosColumna-1>=0 && Tablero[PosFila][PosColumna-1] == 'S'){ 
        res = 1;
    }
    else if(PosColumna+1<N && Tablero[PosFila][PosColumna+1] == 'S'){
        res = 1;
    }
    return res;
}
int SalidaV(char Tablero[N][N], int PosFila, int PosColumna){
    int res = 0;
    if(PosFila-1>=0 && Tablero[PosFila-1][PosColumna] == 'S'){
        res = 1;
    }
    else if(PosFila+1<N && Tablero[PosFila+1][PosColumna] == 'S'){
        res = 1;
    }
    return res;
}
int EsSalida(char Tablero[N][N], int PosFila, int PosColumna){
    int res = SalidaV(Tablero,PosFila,PosColumna) + SalidaH(Tablero,PosFila,PosColumna);
    return res;
}
void CopiarTablero(char Tablero1[N][N], char Tablero2[N][N]){
    for (int i = 0; i < N; i++) {     //recorre la matriz para llenarla
	    for (int j = 0; j < N; j++) {
	        Tablero2[i][j] = Tablero1[i][j];
		}
	}
}
void menu(){
    printf("<-----------------------****----------------------->\n");
    printf(" 1)Generar un Tablero Aleatorio\n");
    printf(" 2)Recorrer el Tablero de forma Recursiva viendo paso a paso.\n");
    printf(" 3)Finalizar Ejecución.\n");
    printf("<-----------------------****----------------------->\n");
}





