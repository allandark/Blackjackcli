#include "fix_cp.h"

#ifdef _WIN32
#include <windows.h>
#endif


void ForceDOSCP()
{
    #ifdef _WIN32
    SetConsoleOutputCP(437);  // Set output code page to CP437
    #endif
}