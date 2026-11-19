#include <stdarg.h>

int __cdecl FID_conflict___vscprintf_p(const wchar_t* format, va_list args);
int __cdecl FID_conflict___vswprintf_p_l(wchar_t* buffer, unsigned count, const wchar_t* format, void* locale, va_list args);
void* operator_new(unsigned int size);
void operator_delete(void* p);

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    void Assign(const wchar_t* s);
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

// FUNCTION: 0x004C3030
void __cdecl ECBase::ECString::Format(void* dest, unsigned short* format, ...)
{
    wchar_t buf[1024];
    ECString* self = (ECString*)dest;
    va_list args;
    va_start(args, format);
    unsigned count = 0x400;
    wchar_t* out = buf;
    int n = FID_conflict___vscprintf_p((const wchar_t*)format, args);
    if (n > 0x3ff) {
        count = n + 1;
        out = new wchar_t[count];
    }
    int r = FID_conflict___vswprintf_p_l(out, count, (const wchar_t*)format, 0, args);
    if (r >= 0) {
        self->Assign(out);
        if (out != buf)
            operator_delete(out);
    }
}
