#include "HeroInfo.h"
#include "CRules.h"
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"
#include <LocString.h>
#include "ECBase/ECString.h"
#include "C2DASource.h"
#include "LocString.h"

#define LOCSTRING_ASSIGN

extern CRules* g_rules;

class StringBuffer : public ECBase::ECString {
public:
    wchar_t gsBuffer[0];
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

// FUNCTION: 0x006CC6A0
void HeroInfo::ReadMetaBackground(Gff4::StructReader reader, LocString* dest)
{
    LocString* out = LocString().CopyTo(dest);
    char buffer[4];
    *(unsigned int*)buffer = 0;
    void* field;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView*)reader.GetTemplateView(&view))->FindFieldById(0x41a5);
    }
    int id1 = reader.ReadDword((unsigned int*)field, (unsigned int*)buffer);
    *(unsigned int*)buffer = 0;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView*)reader.GetTemplateView(&view))->FindFieldById(0x41a6);
    }
    int rowId = reader.ReadDword((unsigned int*)field, (unsigned int*)buffer);
    C2DASource* t1 = (C2DASource*)g_rules->gdaStore->FindTable(5);
    C2DASource* t2 = (C2DASource*)g_rules->gdaStore->FindTable(0xd2);
    if (t1 != 0 && t2 != 0) {
        StringBuffer key;
        if (t1->GetStringByRowId(id1, 0xb49ca166, &key)) {
            int value;
            bool ok = (unsigned char)t2->GetIntByRowId(rowId, ((ECBase::ECString*)&((ECBase::ECString*)&key)->ToLowerAscii())->Crc32(), &value) != 0;
            if (ok) {
                *out = LocString(value);
            }
        }
    }
}
