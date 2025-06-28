#ifndef BASICTASKS_H
#define BASICTASKS_H

void ArrangeCtl(HWND hwnd);
LRESULT CALLBACK PanelWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK TabWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void ResizeCtl(HWND hwnd_MAIN);

#endif