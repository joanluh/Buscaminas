#define __GCC
#include "Utilities.h"
#include "Arrays.h"

#ifdef __DEBUG_FUNCTIONS
    static char fileName[] = "Debug.c";
#endif


int countMinesInLive(){
    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion countMinesInLive() \n\t- archivo %s\n\t- type : int\n", fileName);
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
        printf("- En funcion showMinesDebug(HWND hwnd) \n\t- archivo %s\n\t- type : void\n", fileName);
    #endif // __DEBUG_FUNCTIONS

    int counter_mines = 0;
    int counter_boxes = 0;

    for(int i=0; i<(__MAX_BUTTONS); i++){
        if (!searchBoxes(i,true)){
            printf (" - casilla descartada - [%d]\n",i);
            counter_boxes++;
            showMinesNearby(hwnd,i);
        } else {
            printf(" - Mina encontrada en casilla : [%d]\n",i);
            counter_mines++;
        }
    }

    printf("\nMinas Encontradas : %d\nCasillas Libres : %d\nCasillas Verificadas : %d\n",counter_mines, counter_boxes,(counter_mines+counter_boxes));
    #ifdef __DEBUG_ALL
        debugingAll = !debugingAll;
    #endif
}

void showBox(HWND hwnd, int box){
    #ifdef __CLEAR_CONSOLE
        system("cls");
    #endif // __DEBUG_BOX

    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion showBox(HWND hwnd, [ %d ]) \n\t- archivo %s\n\t- type : void\n",box, fileName);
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
}

void debugRandoms(){
    printIntArray(randomBoxes, __MAX_RANDOMS);
    orderByAsc(randomBoxes, __MAX_RANDOMS);
    orderByDesc(randomBoxes, __MAX_RANDOMS);
}

