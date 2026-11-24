#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void* dlgData;
    unsigned int dlgSize;
    unsigned int ownerId;
    Gff4::StructReader* GetLine(void* out, unsigned int index);
    static int __cdecl ResolveObjectTag(const ECBase::ECString& tag, int ownerId, int a3, int index, int a5);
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
        result = (unsigned int)ResolveObjectTag(s, ownerId, 0, 0, 0);
    }
    if (result == 0xffffffff)
        return ownerId;
    return result;
}

