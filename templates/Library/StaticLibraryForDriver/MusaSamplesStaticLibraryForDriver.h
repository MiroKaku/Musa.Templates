#pragma once

//-:cnd:noEmit
#ifndef STATICLIBRARY_API
#define STATICLIBRARY_API __stdcall
#endif

#ifdef __cplusplus
extern "C" {
#endif

int STATICLIBRARY_API Add(int a, int b);
int STATICLIBRARY_API Subtract(int a, int b);

#ifdef __cplusplus
}
#endif
//+:cnd:noEmit
