#ifndef STATECHECK_H
#define STATECHECK_H

void ctlCreatedCheck(HWND hwnd_ctl, std::wstring wsCtlNum);
void ptrNullCheck(void *ptr);
int cnvDPI(HWND hwnd_MAIN, int intPix);
void errMsgBox(std::wstring wsErr, bool bool_Exit);
bool errMsgChk(BOOL BL, std::wstring wsErr, bool bool_Exit); // overloading
bool errMsgChk(bool BL, std::wstring wsErr, bool bool_Exit);

extern wchar_t wcAppName[];

#endif