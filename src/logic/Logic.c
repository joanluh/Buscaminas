#define __GCC
#include "Utilities.h"
#include "Arrays.h"

int counter = 0;

#ifdef __DEBUG_FUNCTIONS
    static char fileName[] = "Logic.c";
#endif

int randomBox(){
    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion randomBox() \n\t- archivo %s\n\t- type : int\n",fileName);
    #endif // __DEBUG_FUNCTIONS

    int random;
    bool exists;
    do {
        random = rand() % __MAX_BUTTONS;
        exists = existInIntArray(randomBoxes, __MAX_RANDOMS, random);
    } while (exists);
    return random;

    #ifdef __DEBUG_FUNCTIONS
        printf("\t\t- return [%d]\n",random);
    #endif // __DEBUG_FUNCTIONS
    return random;
}

void OnClick(HWND hwnd, int box){
    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion OnClick(HWND hwnd, [ %d ]) \n\t- archivo %s\n\t- type : void\n",box, fileName);
    #endif // __DEBUG_FUNCTIONS

    if(flag){
        #ifdef __DEBUG_FUNCTIONS
            puts("\t\t- bool flag - true\n");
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
    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion searchBoxes([ %d ], [ %s ]) \n\t- archivo %s\n\t- type : bool\n",box, ((inDebug) ? "true" : "false"), fileName);
    #endif // __DEBUG_FUNCTIONS

    int neighboringPositions[8] = {-19,-20,-21,-1,1,19,20,21};
    int boxCopy = 0;
    int current_col = box % 20;

    for(int i=0; i<__MAX_RANDOMS; i++){
        if(box == randomBoxes[i]){
            #ifdef __DEBUG_FUNCTIONS
                puts("\t\t- return [true]");
            #endif // __DEBUG_FUNCTIONS
            return true;
        }
    }

    for(int i=0; i<(int)(sizeof(neighboringPositions)/sizeof(i)); i++){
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
                    #ifdef __DEBUG_ALL
                        if (!debugingAll){
                            printf("   - Mina encontrada en : %d\n",randomBoxes[j]);
                        }
                    #endif

                    #ifdef __DEBUG_BOX
                        printf("   - Mina encontrada en : %d\n",randomBoxes[j]);
                    #endif // __DEBUG_BOX
                    counter++;
                }
            }
        }
    }
    #ifdef __DEBUG_FUNCTIONS
        puts("\t\t- return [false]");
    #endif // __DEBUG_FUNCTIONS
    return false;
}

void mineExplosion(HWND hwnd){
    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion mineExplosion(HWND hwnd) \n\t- archivo %s\n\t- type : void\n", fileName);
    #endif // __DEBUG_FUNCTIONS

    for (int i=0; i<__MAX_RANDOMS; i++){
        SetWindowText(GetDlgItem(hwnd,randomBoxes[i]),"X");
    }
    inGame = false;
}

void showMinesNearby(HWND hwnd, int box){
    #ifdef __DEBUG_FUNCTIONS
        printf("- En funcion showMinesNearby(HWND hwnd, [ %d ]) \n\t- archivo %s\n\t- type : void\n",box,fileName);
    #endif // __DEBUG_FUNCTIONS

    char boxStr[3];
    sprintf(boxStr,"%d",counter);
    SetWindowText(GetDlgItem(hwnd,box),boxStr);
    counter = 0;
}

void WinGame(HWND hwnd){
    #ifdef __DEBUG_FUNCTIONS
        printf("   - En funcion WinGame(HWND hwnd) \n\t- archivo %s\n\t- type : void\n",fileName);
    #endif // __DEBUG_FUNCTIONS

    if((int)globalCounter >= ((__MAX_BUTTONS)-realNumberOfMines)){
        inGame = false;
        #ifdef __DEBUG_ALL
            printf("\n\n   -   Contador global : %d\n   -   Juego terminado con exito\n\n\n",globalCounter);
            return;
        #endif // __DEBUG_ALL
        message(hwnd,"Muy bien, Has ganado!\nDeseas Reiniciar?","Felicidades!",true);

    }
}
