#include <string.h>
struct Font {
    void **vtable;
    char pad04[0x18];
    union { unsigned char flagsByte; volatile unsigned flags; };
};
struct FontState {
    char pad00[0xc];
    Font *font;
    char pad10[0x18];
    short unk28, unk2A;
    unsigned short FUN_0095E7D0(unsigned short);
};
unsigned short __fastcall FUN_0095E7D0(void*, void*, int);
void __cdecl FUN_00917490(char*, const char*, ...);
// Finds hinting characters for a font and reports when none are available.
// FUNCTION: 0x0095E830
void __fastcall FUN_0095E830(FontState *self, void*, char *log)
{
    if (self->font && !self->unk28 && !self->unk2A) {
        char upper[] = "HEFTUVWXZ";
        char lower[] = "zxvwy";
        char *p = upper;
        while (*p) {
            unsigned short a = self->FUN_0095E7D0((unsigned char)*p);
            if (a) {
                p = lower;
                while (*p) {
                    unsigned short b = self->FUN_0095E7D0((unsigned char)*p);
                    if (b) {
                        self->unk2A = a;
                        self->unk28 = b;
                        return;
                    }
                    ++p;
                }
                break;
            }
            ++p;
        }
    }
    if (log) {
        Font *font = self->font;
        const char *italic = (font->flagsByte & 1) ? " Italic" : "";
        const char *bold = ((unsigned char)(font->flags >> 1) & 1) ? " Bold" : "";
        
        FUN_00917490(log + 0x14, "Warning: Font '%s%s%s': No hinting chars (any of 'HEFTUVWXZ' and 'zxvwy'). Auto-Hinting is disabled\n", ((const char* (__thiscall *)(Font*))font->vtable[14])(font), bold, italic);
    }
    self->unk2A = -1;
    self->unk28 = -1;
}



