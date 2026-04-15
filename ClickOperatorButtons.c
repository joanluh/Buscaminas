#define __GCC
#include "Utilities.h"

void reboot(HWND hwnd){
    #ifdef __DEBUG_FUNCTIONS
     printf("   - En funcion reboot(HWND hwnd) - archivo ClickOperatorButtons.c\n      - type : void\n");
    #endif // __DEBUG_FUNCTIONS

    globalCounter = 0;
    inGame = true;
    for (int i=0; i< __MAX_BUTTONS; i++){
        SetWindowText(GetDlgItem(hwnd,i)," ");
    }
    for (int i=0; i<__MAX_RANDOMS; i++) randomBoxes[i] = randomBox();
    realNumberOfMines = countMinesInLive();
}

void message(HWND hwnd,char* msg, char* title, bool option){
    #ifdef __DEBUG_FUNCTIONS
     printf("   - En funcion message(HWND hwnd,char* msg, char* title, bool option) - archivo ClickOperatorButtons.c\n      - type : void\n");
    #endif // __DEBUG_FUNCTIONS

    if(MessageBox(NULL,msg,title, MB_YESNO | MB_ICONWARNING) == IDYES){
        (option) ? reboot(hwnd) : ExitProcess(0);
    }
}




