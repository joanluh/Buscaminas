#define __GCC
#include "Utilities.h"

#ifdef __DEBUG_FUNCTIONS
    static char fileName[] = "ClickOperatorButtons.c";
#endif

void reboot(HWND hwnd){
    #ifdef __DEBUG_FUNCTIONS
     printf("- En funcion reboot(HWND hwnd) \n\t- archivo %s\n\t- type : void\n", fileName);
    #endif // __DEBUG_FUNCTIONS

    #ifdef __DEBUG_ALL
        debugingAll = !debugingAll;
    #endif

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
     printf("- En funcion message(HWND hwnd, [ '%s' ], [ '%s' ], [ %s ]) \n\t- archivo %s\n\t- type : void\n",msg, title, ((option) ? "true" : "false"), fileName);
    #endif // __DEBUG_FUNCTIONS

    if(MessageBox(NULL,msg,title, MB_YESNO | MB_ICONWARNING) == IDYES){
        (option) ? reboot(hwnd) : ExitProcess(0);
    }
}
