#include "CCModule.h"
#include "CClientExoApp.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "CCTrigger.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
// Candidate for 0x0079A1D0 CCTrigger::Load.

#include <windows.h>
#include "ECBase/ECString.h"
#include "ResRef.h"

// Keep the default argument as a distinct temporary with its own lifetime.
class TriggerDefaultString : public ECBase::ECString {
public:
    TriggerDefaultString(const wchar_t* s) : ECBase::ECString(s) {}
};



extern CClientExoApp* g_clientExoApp;


class TriggerDefaultResRef : public CResRef {
public:
    TriggerDefaultResRef(char* s) : CResRef(s) {}
};


namespace Gff4 {
}




// FUNCTION: 0x0079A1D0
int CCTrigger::Load(void* gff, void* gffStruct, int mode)
{
    unsigned int* structHandle = (unsigned int*)gffStruct;
    ResRef local54;
    int result = 0;
    this->vf68();
    if (*(int*)mode != 0) {
        ((CResRef*)&local54)->CopyLowered(CResRef(((Gff4::BlockRef*)mode)->GetStringById(3, TriggerDefaultString(L""))));
        if (((CResRef*)&local54)->IsNotEmpty()) {
            result = this->LoadTemplate(&local54, true, 0);
        }
        result |= this->LoadFromStruct(mode);
    } else if (gff != 0) {
        int success;
        ((CResRef*)&local54)->CopyLowered((const CResRef&)((CResGFF*)gff)->ReadFieldCResRef(structHandle, (char*)"TemplateResRef", &success, TriggerDefaultResRef("")));
        if (success != 0) {
            result = this->LoadTemplate(&local54, false, 0);
        }
        result |= this->ReadFields((CResGFF *)(gff), structHandle, 2);
    }
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 4);
    int id = attr->Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&this->tagText, id);
    ECBase::ECString text;
    ECBase::ECString::Format(&text, L"(%u)%ls", attr->Get(), tagText.c_str());
    vf70((void*)text.c_str());
    vf64();
    return result;
}



