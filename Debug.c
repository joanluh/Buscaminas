#define __GCC
#include "Utilities.h"

void showError(char*);

char fileNameD[] = "Debug.c";

int countMinesInLive(){
    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion countMinesInLive() \n\t- archivo %s\n\t- type : int\n", fileNameD);
    #endif // __DEBUG_FUNCTIONS

    #ifdef __CLEAR_CONSOLE
        system("cls");
    #endif // __CLEAR_CONSOLE

    int counter_mines = 0;
    int counter_boxes = 0;

    for(int i=0; i<(__MAX_BUTTONS); i++){
        (!searchBoxes(i,false)) ? counter_boxes++ : counter_mines++;
    }

    #ifdef __DEBUG_ALL
        printf("\nMinas Encontradas : %d\nCasillas Libres : %d\nCasillas Verificadas : %d\n",counter_mines, counter_boxes,(counter_mines+counter_boxes));
    #endif

    #ifdef __DEBUG_FUNCTIONS
        printf("\t\t- return [%d]\n",counter_mines);
    #endif // __DEBUG_FUNCTIONS
    return counter_mines;
}

void showMinesDebug(HWND hwnd){
    #ifdef __CLEAR_CONSOLE
        system("cls");
    #endif // __DEBUG_BOX

    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion showMinesDebug(HWND hwnd) \n\t- archivo %s\n\t- type : void\n", fileNameD);
    #endif // __DEBUG_FUNCTIONS

    int counter_mines = 0;
    int counter_boxes = 0;

    for(int i=0; i<(__MAX_BUTTONS); i++){
        if (!searchBoxes(i,false)){
            printf (" - casilla verificada - [%d]\n",i);
            counter_boxes++;
            showMinesNearby(hwnd,i);
        } else {
            printf(" - Mina encontrada en casilla : [%d]\n",i);
            counter_mines++;
        }
    }

    printf("\nMinas Encontradas : %d\nCasillas Libres : %d\nCasillas Verificadas : %d\n",counter_mines, counter_boxes,(counter_mines+counter_boxes));
}

void showBox(HWND hwnd, int box){
    #ifdef __CLEAR_CONSOLE
        system("cls");
    #endif // __DEBUG_BOX

    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion showBox(HWND hwnd, [ %d ]) \n\t- archivo %s\n\t- type : void\n",box, fileNameD);
    #endif // __DEBUG_FUNCTIONS

    printf("casilla %d presionada : \n\n",box);

    if(searchBoxes(box,true)){
        printf(" - La casilla presionada [%d] es una mina\n",box);
        SetWindowText(GetDlgItem(hwnd,box),"X");
    }else{
        puts("\n\nResultados:\n");
        (counter > 8) ? puts(" - Fallo en el conteo de minas (conteo irregular), vuelve a intentarlo\n"):
            (counter != 0) ? printf(" - Minas encontradas : %d\n",counter) :
                puts(" - No se encontraron minas\n");
        showMinesNearby(hwnd,box);
    }

    /*
    int neighboringPositions[8] = {-19,-20,-21,-1,1,19,20,21};
    int boxCopy = 0;
    int current_col = box % 20;

    for (int i=0; i<__MAX_RANDOMS; i++){
        if(box == randomBoxes[i]) {
            printf(" - La casilla presionada [%d] es una mina\n",randomBoxes[i]);
            SetWindowText(GetDlgItem(hwnd,box),"X");
            return;
        }
    }

    printf("Verificacion de casillas circundantes:\n");
    for (int i=0; i<sizeof(neighboringPositions)/sizeof(i); i++){
        printf(" - Iteracion no. %d\n",(i+1));
        boxCopy = box + neighboringPositions[i];
        if ((boxCopy < 0) || (boxCopy > __MAX_BUTTONS)) continue;

        int neighbor_col = boxCopy % 20;
        if (abs(current_col - neighbor_col) > 1) continue;

        for(int j=0; j<__MAX_RANDOMS; j++){
            if (boxCopy == randomBoxes[j]) {
                printf("   - Mina encontrada en : %d\n",randomBoxes[j]);
                counter++;
            }
        }
    }


    puts("\n\nResultados:\n");
    (counter > 8) ? puts(" - Fallo en el conteo de minas (conteo irregular), vuelve a intentarlo\n"):
        (counter != 0) ? printf(" - Minas encontradas : %d",counter) :
            puts(" - No se encontraron minas");
    showMinesNearby(hwnd,box);
    */
}

