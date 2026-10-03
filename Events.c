#define __GCC
#include "Utilities.h"

char fileNameE[] = "Events.c";

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMessage, WPARAM wParam, LPARAM lParam){
    #ifdef __DEBUG_FUNCTIONS
        //La funci�n se llama muchas veces, por lo que relentiza el programa en modo debug
        //printf("   - En funcion WindowProc() \n\t- archivo %s\n\t- type : CALLBACK\n",fileNameE);
    #endif // __DEBUG_FUNCTIONS
    switch(uMessage){
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_CLOSE:
        message(hwnd,"Estas seguro de salir?","Atenci�n",false);
        return 0;
    case WM_COMMAND:
        switch(LOWORD(wParam)){
        case __BUTTON_REBOOT:
            message(hwnd,"�Estas seguro de reiniciar?","Atenci�n",true);
            break;
        case __BUTTON_FLAG:
            flag = true;
            break;
        default:
            #ifdef __DEBUG_BOX
                showBox(hwnd, (int)wParam);
                break;
            #elifdef __DEBUG_ALL
                showMinesDebug(hwnd);
                break;
            #endif
            if(inGame) {
                OnClick(hwnd,(int)wParam);
            }
            break;
        }
        puts("\n");
        break;
    }
    return DefWindowProc(hwnd,uMessage,wParam,lParam);
}
