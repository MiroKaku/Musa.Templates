#include "PrecompiledHeader.h"
#include <stdio.h>

namespace MusaSamplesConsoleApp
{
    extern"C" int wmain(int argc, wchar_t* argv[], wchar_t* envp[])
    {
        UNREFERENCED_PARAMETER(argc);
        UNREFERENCED_PARAMETER(argv);
        UNREFERENCED_PARAMETER(envp);

        printf("MusaSamplesConsoleApp build in %s - %s\n",
            __DATE__, __TIME__);

        return 0;
    }
}
