#include "JournalEntry.h"

// FUNCTION: 0x006EBD60
JournalEntry::JournalEntry()
    : resRef(ECBase::ECString()),
      unk80(LocString()),
      description(LocString()),
      parentPlot(ECBase::ECString()),
      areaTag(ECBase::ECString()),
      completed(false),
      name(L""),
      updated(false),
      offerId(ECBase::ECString())
{
    AddNamedMember(L"ResRef", &resRef);
    AddNamedMember(L"Name", &this->unk80);
    AddNamedMember(L"Description", &description);
    AddNamedMember(L"ParentPlot", &parentPlot);
    AddNamedMember(L"AreaTag", &areaTag);
    AddNamedMember(L"Completed", &completed);
    AddNamedMember(L"PlotGroup", &name);
    AddNamedMember(L"Updated", &updated);
    AddNamedMember(L"OfferId", &offerId);
}

// FUNCTION: 0x006EC320 JournalEntry::~JournalEntry
void EmitJournalEntryDestructor(JournalEntry* object)
{
    object->JournalEntry::~JournalEntry();
}
