#include "CRules.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion types bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#define wstring StructReaderWString
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring
#undef TemplateView
#define LOCSTRING_ASSIGN
#include <LocString.h>









extern CRules* g_rules;

class HeroInfo {
public:
    void ReadMetaGender(Gff4::StructReader reader, LocString* dest);
};

// FUNCTION: 0x006CC570
void HeroInfo::ReadMetaGender(Gff4::StructReader reader, LocString* dest)
{
    LocString* out = LocString().CopyTo(dest);
    dest = 0;

    struct { unsigned int q[4]; } view;
    void* field = ((Gff4::TemplateView*)reader.GetTemplateView(&view))->FindFieldById(0x41a4);
    int rowId = reader.ReadDword((unsigned int*)field, (unsigned int*)&dest);
    C2DASource* table = g_rules->gdaStore->FindTable(0x5c);
    if (table != 0) {
        int value;
        if (table->GetIntByRowId(rowId, 0xb22d0123, &value)) {
            *out = LocString(value);
        }
    }
}

