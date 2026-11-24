// LTCG probe caller: constructs a RefHandle in place (aligned root, as WinMain is).
#include <new>
#include "RefHandle.h"
double volatile g_ltcgD;
char g_ltcgBuf[64];
extern "C" void __cdecl ltcg_entry(void) { volatile double keep = g_ltcgD; new (g_ltcgBuf) RefHandle(); g_ltcgD = keep; }
