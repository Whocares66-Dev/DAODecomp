#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declarations bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#define wstring StructReaderWString
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring
#undef TemplateView
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void* dlgData;
    unsigned int dlgSize;
    unsigned int ownerId;
    Gff4::StructReader* GetLine(void* out, unsigned int index);
    static int __cdecl ResolveObjectTag(std::wstring* tag, int ownerId, int a3, int index, int a5);
    unsigned int LineSpeaker(unsigned int lineIndex);
};

// FUNCTION: 0x007F0210
unsigned int Conversation::LineSpeaker(unsigned int lineIndex)
{
    int local48[4];
    int local38[4];
    void* defaultValue = &DAT_00adef14;
    Gff4::StructReader* reader = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local48, lineIndex);
    void* field = reinterpret_cast<Gff4::TemplateView*>(reader->GetTemplateView(local38))->FindFieldById(0x2faa);
    const wchar_t* s = (const wchar_t*)reader->ReadStringPtr(field, &defaultValue);
    unsigned int result;
    {
        std::wstring tag(s);
        result = (unsigned int)ResolveObjectTag(&tag, ownerId, 0, 0, 0);
    }
    if (result == 0xffffffff)
        return ownerId;
    return result;
}

