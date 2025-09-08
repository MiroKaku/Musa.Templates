#include "PrecompiledHeader.h"
#include "MusaSamplesStaticLibraryForDriver.h"

extern "C" int STATICLIBRARY_API Add(int a, int b)
{
    return a + b;
}

extern "C"  int STATICLIBRARY_API Subtract(int a, int b)
{
    return a - b;
}
