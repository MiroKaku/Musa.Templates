#include "PrecompiledHeader.h"
#include "MusaSamplesDynamicLibrary.h"

extern "C" int DYNAMICLIBRARY_API Add(int a, int b)
{
    return a + b;
}

extern "C"  int DYNAMICLIBRARY_API Subtract(int a, int b)
{
    return a - b;
}
