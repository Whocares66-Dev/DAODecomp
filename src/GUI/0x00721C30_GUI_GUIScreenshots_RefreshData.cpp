#include "GUI/GUIScreenshots.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/PNGFileAccess.h"

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false) {}
inline ECFileAccess::PNGFileAccess::~PNGFileAccess() {}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> StrAttr;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttr;

template<class Elem, class List>
__forceinline void PushToList(List& list, const Elem& value) {
    ECBase::ECDynArray<Elem>* values = list.GetValueAddress();
    values->push_back(value);
}

template<> void std::vector<StrAttr>::push_back(const StrAttr&);
template<> void std::vector<BoolAttr>::push_back(const BoolAttr&);

template<> inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair() : first(), second() {}
template<> inline __declspec(noinline) ECFileAccess::DirectoryEntry* ECBase::ECList<ECFileAccess::DirectoryEntry>::front(Cursor* cursor) {
    cursor->first = begin();
    cursor->second = (cursor->first != end());
    return cursor->second ? &*cursor->first : &unkC;
}
template<> inline __declspec(noinline) ECFileAccess::DirectoryEntry* ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(Cursor* cursor) {
    if (cursor->second) {
        ++cursor->first;
        cursor->second = (cursor->first != end());
    }
    return cursor->second ? &*cursor->first : &unkC;
}

namespace ECFileAccess {
bool __cdecl FindFiles(const ECBase::ECString& path, const ECBase::ECString& pattern, ECBase::ECList<DirectoryEntry>& files, bool sort);
}

extern const unsigned int DAT_00AF0444;
extern const unsigned int DAT_00AF0458;

// FUNCTION: 0x00721C30
void GUI::GUIScreenshots::RefreshData()
{
    ClearLists();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"SCREENSHOTS")), L"*.png", files, true);
    ECBase::ECString dir = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"SCREENSHOTS"));

    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
    files.front(&it);
    while (it.second) {
        {
            ECFileAccess::DirectoryEntry entry(it.second ? *it.first : files.unkC);
            ECFileAccess::PNGFileAccess png(dir + entry.name, DAT_00AF0444, DAT_00AF0458, 2);
            if (png.handle != INVALID_HANDLE_VALUE && png.descriptionWritten == 1) {
                ECBase::ECString desc;
                png.ReadTextChunk(static_cast<const ECBase::ECString&>(L"Description"), &desc);

                PushToList<StrAttr>(listA, entry.name);
                listA.NotifyObservers();

                PushToList<BoolAttr>(listD, false);
                listD.NotifyObservers();

                PushToList<BoolAttr>(listC, false);
                listC.NotifyObservers();

                PushToList<StrAttr>(listB, desc);
                listB.NotifyObservers();

                PushToList<BoolAttr>(listE, false);
                listE.NotifyObservers();
            }
        }
        files.GetNext(&it);
    }
}
