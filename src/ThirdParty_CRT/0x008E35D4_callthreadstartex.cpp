#include <windows.h>
#pragma optimize("s", on)
struct thread_data {
    char pad0[0x54];
    unsigned (__stdcall *initaddr)(void*);
    void* initarg;
};
extern "C" thread_data* __cdecl _getptd();
extern "C" __declspec(noreturn) void __cdecl _endthreadex(unsigned);
extern "C" int __cdecl _XcptFilter(unsigned long, struct _EXCEPTION_POINTERS*);
extern "C" __declspec(noreturn) void __cdecl _exit(int);
// FUNCTION: 0x008E35D4
void __cdecl _callthreadstartex()
{
    thread_data* p = _getptd();
    __try {
        _endthreadex(p->initaddr(p->initarg));
    } __except (_XcptFilter(GetExceptionCode(), GetExceptionInformation())) {
        _exit(GetExceptionCode());
    }
}
