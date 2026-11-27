#include "GUI/GUIPaperdoll.h"
#include "GUI/GUICharGen.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECResMan/ResMan.h"

typedef ECBase::ECList<ECFileAccess::DirectoryEntry> DirectoryList;
__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false) {}
template<> inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair() : first(), second() {}
template<> inline __declspec(noinline) ECFileAccess::DirectoryEntry* ECBase::ECList<ECFileAccess::DirectoryEntry>::front(Cursor* cursor) {
    if (empty()) {
        cursor->second = false;
        return &unkC;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}
template<> inline __declspec(noinline) ECFileAccess::DirectoryEntry* ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(Cursor* cursor) {
    if (cursor->second) {
        ++cursor->first;
        cursor->second = (cursor->first != end());
    }
    return cursor->second ? &*cursor->first : &unkC;
}
template<> std::list<ECFileAccess::DirectoryEntry>::size_type std::list<ECFileAccess::DirectoryEntry>::size() const;
template<> void std::vector<GUI::GUIPaperdoll::CharData*>::push_back(GUI::GUIPaperdoll::CharData* const&);

namespace ECFileAccess {
bool FindFiles(const ECBase::ECString& directory, const ECBase::ECString& pattern, DirectoryList& files, bool sort);
}
extern CClientExoApp* g_clientExoApp;

static __forceinline void AddSeededSource(const ECBase::ECString& name)
{
    ECResMan::Manager()->AddSource(&name, false, 40000, 0, 0, 1, 0);
}

typedef GUI::GUIPaperdoll::CharData SeededCharacter;
static __forceinline void AppendCharacter(ECBase::ECDynArray<SeededCharacter*>& characters, SeededCharacter* character)
{
    characters.push_back(character);
}

// FUNCTION: 0x007BB090
bool GUI::GUIPaperdoll::HandleMessage_LoadSeededCharactersMessage(void*)
{
    ECBase::ECDynArray<CharData*>* characters = attr100.GetValueAddress();
    characters->DestroyAll(false);
    GUICharGen* scene = static_cast<GUICharGen*>(g_clientExoApp->guiSystem->Scene(1));
    if (scene && scene->paperdoll110) {
        DirectoryList files((ECFileAccess::DirectoryEntry()));
        ECBase::ECString directory(ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"SEEDEDCHARACTERS")));
        ECFileAccess::FindFiles(directory, "*.chr", files, true);
        DirectoryList::Cursor cursor;
        files.front(&cursor);
        const unsigned int count = files.size();
        AddSeededSource(L"SEEDEDCHARACTERS:");
        for (unsigned int i = 0; i < count; ++i) {
            CharData character;
            ECFileAccess::DirectoryEntry& entry = cursor.second ? *cursor.first : files.unkC;
            ReadCharFile(&entry.name, &character);
            AppendCharacter(*characters, new CharData(character));
            files.GetNext(&cursor);
        }
        ECResMan::Manager()->ReleaseSource(static_cast<const ECBase::ECString&>(L"SEEDEDCHARACTERS:"));
    }
    attr100.NotifyObservers();
    return true;
}
