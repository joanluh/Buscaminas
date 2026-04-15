#define __GCC
#include "Utilities.h"

int counter = 0;

int randomBox(){
    #ifdef __DEBUG_FUNCTIONS
        printf("   - En funcion randomBox() - archivo Logic.c\n      - type : int\n");
    #endif // __DEBUG_FUNCTIONS

    int random = rand() % __MAX_BUTTONS-1;
    for(int i=0; i<__MAX_RANDOMS; i++){
        if(random == randomBoxes[i]){
            random = rand() % __MAX_BUTTONS-1;
            i--;
        }
    }

    #ifdef __DEBUG_FUNCTIONS
        printf("      - return [%d]\n",random);
        #endif // __DEBUG_FUNCTIONS
    return random;
}

void OnClick(HWND hwnd, int box){
    #ifdef __DEBUG_FUNCTIONS
    printf("   - En funcion OnClick(HWND hwnd, int box) - archivo Logic.c\n      - type : void\n");
    #endif // __DEBUG_FUNCTIONS

    if(flag){
        #ifdef __DEBUG_FUNCTIONS
        puts("      - bool flag - true\n");
        #endif // __DEBUG_FUNCTIONS
        SetWindowText(GetDlgItem(hwnd,box),"#");
        flag = false;
    }else if(!searchBoxes(box,true)){
        globalCounter++;
        showMinesNearby(hwnd, box);
        WinGame(hwnd);
    }else{
        mineExplosion(hwnd);
        message(hwnd,"Haz perdido\nDeseas reiniciar?","Game Over",true);
    }
}

bool searchBoxes(int box, bool inDebug){
    if(inDebug){
        #ifdef __DEBUG_FUNCTIONS
        printf("   - En funcion searchBoxes(int box, bool inDebug) - archivo Logic.c\n      - type : bool\n");
        #endif // __DEBUG_FUNCTIONS
    }

    int neighboringPositions[8] = {-19,-20,-21,-1,1,19,20,21};
    int boxCopy = 0;
    int current_col = box % 20;

    for(int i=0; i<__MAX_RANDOMS; i++){
        if(box == randomBoxes[i]){
            if(inDebug){
                #ifdef __DEBUG_FUNCTIONS
                puts("      - return [true]");
                #endif // __DEBUG_FUNCTIONS
            }
            return true;
        }
    }

    for(int i=0; i<sizeof(neighboringPositions)/sizeof(i); i++){
        if(inDebug){
            #ifdef __DEBUG_BOX
            printf(" - Iteracion no. %d\n",(i+1));
            #endif // __DEBUG_BOX
        }
        boxCopy = box + neighboringPositions[i];
        if ((boxCopy < 0) || (boxCopy > __MAX_BUTTONS)) continue;

        int neighbor_col = boxCopy % 20;
        if (abs(current_col - neighbor_col) > 1) continue;

        for(int j=0; j<__MAX_RANDOMS; j++){
            if (boxCopy == randomBoxes[j]){
                if(inDebug){
                    #ifdef __DEBUG_BOX
                    printf("   - Mina encontrada en : %d\n",randomBoxes[j]);
                    #endif // __DEBUG_BOX
                    counter++;
                }
            }
        }
    }
    if(inDebug){
        #ifdef __DEBUG_FUNCTIONS
        puts("      - return [false]");
        #endif // __DEBUG_FUNCTIONS
    }
    return false;
}

void mineExplosion(HWND hwnd){
    #ifdef __DEBUG_FUNCTIONS
    printf("   - En funcion mineExplosion(HWND hwnd) - archivo Logic.c\n      - type : void\n");
    #endif // __DEBUG_FUNCTIONS

    for (int i=0; i<__MAX_RANDOMS; i++){
        SetWindowText(GetDlgItem(hwnd,randomBoxes[i]),"X");
    }
    inGame = false;
}

void showMinesNearby(HWND hwnd, int box){
    #ifdef __DEBUG_FUNCTIONS
    printf("   - En funcion showMinesNearby(HWND hwnd, int box) - archivo Logic.c\n      - type : void\n");
    #endif // __DEBUG_FUNCTIONS

    char boxStr[3];
    sprintf(boxStr,"%d",counter);
    SetWindowText(GetDlgItem(hwnd,box),boxStr);
    counter = 0;
}

void WinGame(HWND hwnd){
    #ifdef __DEBUG_FUNCTIONS
     printf("   - En funcion WinGame(HWND hwnd) - archivo Logic.c\n      - type : void\n");
    #   endif // __DEBUG_FUNCTIONS

    if(globalCounter >= (__MAX_BUTTONS)-realNumberOfMines){
        inGame = false;
        #ifdef __DEBUG_ALL
        printf("\n\n   -   Contador global : %d\n   -   Juego terminado con exito\n\n\n",globalCounter);
        return;
        #endif // __DEBUG_ALL
        message(hwnd,"Muy bien, Has ganado!\nDeseas Reiniciar?","Felicidades!",true);

    }
}
