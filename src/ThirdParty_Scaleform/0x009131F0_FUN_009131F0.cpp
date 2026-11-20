#include <stdarg.h>

struct Sink {
    virtual void vf0();
    virtual void vfv(int a, int b, va_list args);
};

// Forwards a printf-style call (a, b, ...) to virtual slot 1 with the variadic arguments as a va_list.
// FUNCTION: 0x009131F0
void FUN_009131F0(Sink* s, int a, int b, ...)
{
    va_list args;
    va_start(args, b);
    s->vfv(a, b, args);
}
