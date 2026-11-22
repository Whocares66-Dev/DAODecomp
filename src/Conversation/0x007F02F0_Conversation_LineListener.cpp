#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declarations bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
// Supply the pointer constructor alongside the header's copy constructor.
#define throw() throw(); wstring(const wchar_t* s)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef throw
#undef TemplateView

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    int dlgSize;
    unsigned int ownerId;
    unsigned int otherId;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    static unsigned int ResolveObjectTag(std::wstring* tag, unsigned int ownerId, int a, int b, int c);
    unsigned int LineListener(unsigned int index);
};

// FUNCTION: 0x007F02F0
unsigned int Conversation::LineListener(unsigned int index)
{
    void* defaultValue = &DAT_00adef14;
    int local48[4];
    int local38[4];
    Gff4::StructReader* reader = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local48, index);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local38))->FindFieldById(0x2fab);
    void* s = reader->ReadStringPtr(field, &defaultValue);
    unsigned int r;
    {
        std::wstring tag((const wchar_t*)s);
        r = ResolveObjectTag(&tag, ownerId, 0, 0, 0);
    }
    if (r == 0xffffffff) {
        return otherId;
    }
    return r;
}
