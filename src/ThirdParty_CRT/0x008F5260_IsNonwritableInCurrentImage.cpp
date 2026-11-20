#include <windows.h>
extern "C" IMAGE_DOS_HEADER __ImageBase;
extern "C" int __cdecl _ValidateImageBase(unsigned char*);
extern "C" IMAGE_SECTION_HEADER* __cdecl _FindPESection(unsigned char*, unsigned long);
// FUNCTION: 0x008F5260
int __cdecl _IsNonwritableInCurrentImage(unsigned char* target)
{
    unsigned char* base = (unsigned char*)&__ImageBase;
    IMAGE_SECTION_HEADER* section;
    unsigned long rva;
    __try {
        if (!_ValidateImageBase(base)) return 0;
        rva = target - base;
        section = _FindPESection(base, rva);
        if (!section) return 0;
        return (section->Characteristics & IMAGE_SCN_MEM_WRITE) == 0;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION) {
        return 0;
    }
}
