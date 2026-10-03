#ifndef UTILITIES_H
    #define UTILITIES_H

    #include "Header.h"

    #ifdef __GCC
        void OnClick(HWND,int);
        bool searchBoxes(int,bool);
        void mineExplosion(HWND);
        void showMinesNearby(HWND,int);
        void WinGame(HWND);

        void reboot(HWND);
        void message(HWND,char*,char*,bool);
    #endif // __GCC
#endif // UTILITIES_H
