#define __MAIN
#include "Header.h"

int randomBoxes[__MAX_RANDOMS];
bool flag = false;
bool inGame = true;
unsigned int globalCounter = 0;
int realNumberOfMines = 0;

#ifdef __DEBUG_ALL
    bool debugingAll = true;
#endif

#ifdef __DEBUG_FUNCTIONS
    static char fileName[] = "Window.c";
#endif

#ifndef __DEBUG_RANDOMS
    int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd){
        (void)hPrevInstance;
        (void)lpCmdLine;

        srand((unsigned int)time(NULL));
        unsigned int x = 0;
        unsigned int y = 0;
        unsigned int BTN = 0;
        for (int i=0; i<__MAX_RANDOMS; i++){
            randomBoxes[i] = randomBox();
        }
        realNumberOfMines = countMinesInLive();

        #ifdef __DEBUG_FUNCTIONS
            printf("- En funcion WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) \n\t- archivo %s\n\t- function main\n\n\n",fileName);
        #endif // __DEBUG_FUNCTIONS

        WNDCLASS ventana = {0};
        ventana.lpfnWndProc = WindowProc;
        ventana.hInstance = hInstance;
        ventana.lpszClassName = "Minas";
        RegisterClass(&ventana);

        HWND hwnd = CreateWindowEx(0,"Minas","BuscaMinas",WS_OVERLAPPEDWINDOW,
                                    480,150,415,480,
                                    NULL,NULL,hInstance,NULL);

        for (int i=0; i<20; i++){
            for (int j=0; j<20; j++){
                CreateWindow("BUTTON", "", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                        x,y,20,20, hwnd,(HMENU)(intptr_t)BTN, hInstance, NULL);
                x += 20;
                BTN++;
            }
            y += 20;
            x = 0;
        }

        CreateWindow("BUTTON", "Reiniciar", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                    0,405,200,30, hwnd,(HMENU)(intptr_t)__BUTTON_REBOOT, hInstance, NULL);
        CreateWindow("BUTTON", "Bandera", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                    200,405,200,30, hwnd,(HMENU)(intptr_t)__BUTTON_FLAG, hInstance, NULL);

        ShowWindow(hwnd, nShowCmd);

        MSG msg;
        while(GetMessage(&msg,NULL,0,0)){
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        return 0;
    }
#endif

#ifdef __DEBUG_RANDOMS

int main(void) {
    for (int i=0; i<__MAX_RANDOMS; i++){
        randomBoxes[i] = randomBox();
    }

    debugRandoms();
    return 0;
}

#endif
