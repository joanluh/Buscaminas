#define __GCC
#include "Utilities.h"

char fileNameC[] = "ClickOperatorButtons.c";

void reboot(HWND hwnd){
    #ifdef __DEBUG_FUNCTIONS
     printf("- En funcion reboot(HWND hwnd) \n\t- archivo %s\n\t- type : void\n", fileNameC);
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
     printf("- En funcion message(HWND hwnd, [ STR ], [ STR ], [ %s ]) \n\t- archivo %s\n\t- type : void\n",((option) ? "true" : "false"), fileNameC);
    #endif // __DEBUG_FUNCTIONS

    if(MessageBox(NULL,msg,title, MB_YESNO | MB_ICONWARNING) == IDYES){
        (option) ? reboot(hwnd) : ExitProcess(0);
    }
}




