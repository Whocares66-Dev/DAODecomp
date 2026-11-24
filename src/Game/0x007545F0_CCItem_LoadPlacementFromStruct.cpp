#include "CCItem.h"
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "CItem.h"  // verified class header (tools/adopt.py)
// These independently verified headers also describe their private string shim.
#define wstring StructReaderWString
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring






extern CRules* g_rules;




// FUNCTION: 0x007545F0
unsigned char CCItem::LoadPlacementFromStruct(void* gff4Struct, int b)
{
    if (!CCObject::LoadPlacementFromStruct(gff4Struct, b)) {
        return 0;
    }
    Gff4::StructReader* reader = (Gff4::StructReader*)gff4Struct;
    b = baseItemRow;
    int viewBuf[4];
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(viewBuf))->FindFieldById(1000);
    int v = reader->ReadDword((unsigned int*)field, (unsigned int*)&b);
    ((CItem*)this)->SetBaseItem(v);
    C2DASource* table = g_rules->gdaStore->FindTable(6);
    if (table != 0) {
    unsigned short row = baseItemRow;
    if (table->FindRow(row) != -1) {
        b = stackSize.Get();
        typedef int (__thiscall Gff4::StructReader::*ReadDwordResult)(unsigned int, unsigned int*);
        SetStackSize((reader->*reinterpret_cast<ReadDwordResult>(&Gff4::StructReader::ReadDwordById))(0x3ea, (unsigned int*)&b));
        *(unsigned char*)&b = variation;
        ((CItem*)this)->SetVariation(reader->ReadByteById(0x3ef, (unsigned char*)&b));
        return 1;
    }
    }
    return 0;
}
