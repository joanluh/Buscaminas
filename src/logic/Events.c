#define __GCC
#include "Utilities.h"

#ifdef __DEBUG_FUNCTIONS
    //static char fileName[] = "Events.c";
#endif

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMessage, WPARAM wParam, LPARAM lParam){
    #ifdef __DEBUG_FUNCTIONS
        //La funci�n se llama muchas veces, por lo que relentiza el programa en modo debug
        //printf("   - En funcion WindowProc() \n\t- archivo %s\n\t- type : CALLBACK\n",fileName);
    #endif // __DEBUG_FUNCTIONS
    switch(uMessage){
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_CLOSE:
        message(hwnd,"Estas seguro de salir?","Atencion",false);
        return 0;
    case WM_COMMAND:
        switch(LOWORD(wParam)){
        case __BUTTON_REBOOT:
            message(hwnd,"Estas seguro de reiniciar?","Atencion",true);
            break;
        case __BUTTON_FLAG:
            flag = true;
            break;
        default:
            #ifdef __DEBUG_BOX
                showBox(hwnd, (int)wParam);
                break;
            #elif defined(__DEBUG_ALL)
                if (debugingAll){
                    showMinesDebug(hwnd);
                } else {
                    showBox(hwnd, (int)wParam);
                }
                break;
            #endif
            if(inGame) {
                OnClick(hwnd,(int)wParam);
            }
            break;
        }
        #if defined(__DEBUG_BOX) || defined(__DEBUG_ALL) || defined(__DEBUG_FUNCTIONS)
            puts("\n");
        #endif

        break;
    }
    return DefWindowProc(hwnd,uMessage,wParam,lParam);
}
