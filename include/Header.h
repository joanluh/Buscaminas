// C:\> mingw32-make  ->  para crear el ejecutable .exe
// C:\> .\minas.exe  ->  para ejecutar el programa
// C:\> mingw32-make clean  ->  para borrar el ejecutable .exe

#ifndef HEADER_H
    #define HEADER_H
    #define __MAX_RANDOMS 80
    #define __MAX_BUTTONS 400
    #define __BUTTON_REBOOT 401
    #define __BUTTON_FLAG 402

    #include <windows.h>
    #include <stdlib.h>
    #include <time.h>
    #include <stdio.h>
    #include <stdbool.h>
    #include <string.h>

    //#define __DEBUG_BOX
    #define __DEBUG_ALL
    //#define __DEBUG_FUNCTIONS
    //#define __DEBUG_RANDOMS

    #define __CLEAR_CONSOLE

    #ifdef __DEBUG_ALL
        extern bool debugingAll;
    #endif

    int randomBox();

    extern int randomBoxes[__MAX_RANDOMS];
    extern unsigned int globalCounter;
    extern int counter;
    extern int realNumberOfMines;
    extern bool flag;
    extern bool inGame;

    void showMinesDebug(HWND);
    int countMinesInLive();
    void showBox(HWND,int);

    void debugRandoms();

    #ifdef __MAIN
        LRESULT CALLBACK WindowProc(HWND,UINT,WPARAM,LPARAM);
    #endif // __MAIN
#endif // HEADER_H
