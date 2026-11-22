#include "CRules.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy helper stand-ins from the canonical declarations above/below.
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
    void ReadMetaRace(Gff4::StructReader reader, LocString* dest);
};

// FUNCTION: 0x006CC440
void HeroInfo::ReadMetaRace(Gff4::StructReader reader, LocString* dest)
{
    LocString* out = LocString().CopyTo(dest);
    dest = 0;

    struct { unsigned int q[4]; } view;
    void* field = ((Gff4::TemplateView*)reader.GetTemplateView(&view))->FindFieldById(0x41a5);
    int rowId = reader.ReadDword((unsigned int*)field, (unsigned int*)&dest);
    C2DASource* table = g_rules->gdaStore->FindTable(0x5);
    if (table != 0) {
        int value;
        if (table->GetIntByRowId(rowId, 0xb22d0123, &value)) {
            *out = LocString(value);
        }
    }
}
