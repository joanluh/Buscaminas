#define __GCC
#include "Utilities.h"

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMessage, WPARAM wParam, LPARAM lParam){
    switch(uMessage){
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_CLOSE:
        message(hwnd,"Estas seguro de salir?","Atención",false);
        return 0;
    case WM_COMMAND:
        switch(LOWORD(wParam)){
        case __BUTTON_REBOOT:
            message(hwnd,"¿Estas seguro de reiniciar?","Atención",true);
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
            if(inGame) OnClick(hwnd,(int)wParam);
            break;
        }
        puts("\n");
        break;
    }
    return DefWindowProc(hwnd,uMessage,wParam,lParam);
}
