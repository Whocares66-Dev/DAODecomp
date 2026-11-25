#include "CResRef.h"
#include "CResGFF.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CCItem.h"
#include "SmartData/Attribute.h"
// Candidate for 0x00753800 CCItem::LoadFromListEntry. Check: python tools/daocheck.py <this file>

#include "ResRef.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
class CResGFF;






;

extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00753800
int CCItem::LoadFromListEntry(CResGFF* gff, unsigned int* entry)
{
    int success = 0;
    struct Buffers { char pad; char tmp[0x41]; char out[0x41]; char res2[0x41]; char res1[0x43]; } buffers;
    char *tmp = buffers.tmp, *out = buffers.out, *res2 = buffers.res2, *res1 = buffers.res1;
    ((CResRef*)tmp)->FromCString("");
    gff->ReadFieldCResRef((CResRef*)res1, entry, "TemplateResRef", &success, tmp);
    if (success == 0) {
        ((CResRef*)tmp)->FromCString("");
        void* src = gff->ReadFieldCResRef((CResRef*)res2, entry, "InventoryRes", &success, tmp);
        ((CResRef*)res1)->CopyLowered(out, src);
        if (success == 0) goto fields;
    }
    if (((CResRef*)res1)->GetLength() > 0) {
        int ok = LoadTemplate(res1, false, 0);
        success = ok;
        if (!ok) return false;
        ECBase::ECString text(((ResRef*)res1)->ToCString());
        *(ECBase::ECString*)((char*)this + 0x1cc) = text;
    }
fields:
    ReadEntryFields(gff, entry);
    int b = ((SmartData::Attribute*)((char*)this + 4))->Get();
    g_clientExoApp->GetModule()->SetNamedSlot((ECBase::ECString *)((char*)this + 0xb8), b);
    vf64();
    return true;
}
