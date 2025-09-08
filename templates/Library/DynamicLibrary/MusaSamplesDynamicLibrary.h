#pragma once

//-:cnd:noEmit
#ifndef DYNAMICLIBRARY_API
#define DYNAMICLIBRARY_API __stdcall
#endif

#ifdef __cplusplus
extern "C" {
#endif

int DYNAMICLIBRARY_API Add(int a, int b);
int DYNAMICLIBRARY_API Subtract(int a, int b);

#ifdef __cplusplus
}
#endif
//+:cnd:noEmit
