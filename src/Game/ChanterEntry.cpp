#include "ChanterEntry.h"
#include "LocString.h"

// FUNCTION: 0x006ECC40
ChanterEntry::ChanterEntry()
    : name(LocString()), journalText(LocString()), accepted(false),
      plotRef(ECBase::ECString()), field_FC(ECBase::ECString())
{
    AddNamedMember(L"PlotName", &name);
    AddNamedMember(L"JournalText", &journalText);
    AddNamedMember(L"PlotResRef", &plotRef);
    AddNamedMember(L"Accepted", &accepted);
    acceptFlag = 0;
}

// FUNCTION: 0x006ECF20 ChanterEntry::~ChanterEntry
void EmitChanterEntryDestructor(ChanterEntry* object)
{
    object->ChanterEntry::~ChanterEntry();
}
