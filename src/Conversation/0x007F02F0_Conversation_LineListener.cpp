#include "Conversation.h"
#include <string>
namespace std {
template<> wstring::basic_string(const wchar_t*);
template<> wstring::~basic_string();
}
#include "dao_vc8_intrin.h"
#include <stddef.h>
#include <xmmintrin.h>
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StringStorage.h"
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

extern unsigned short DAT_00adef14;


// FUNCTION: 0x007F02F0
unsigned int Conversation::LineListener(unsigned int index)
{
    void* defaultValue = &DAT_00adef14;
    int local48[4];
    int local38[4];
    Gff4::StructReader* reader = (Gff4::StructReader *)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(local48, index));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local38))->FindFieldById(0x2fab);
    void* s = reader->ReadStringPtr(field, &defaultValue);
    unsigned int r;
    {
        Gff4::StringStorage tag((const wchar_t*)s);
        r = ResolveObjectTag((ECBase::ECString *)(&tag.value()), ownerId, 0, 0, 0);
    }
    if (r == 0xffffffff) {
        return otherId;
    }
    return r;
}
