#include "Messages/MessageReceiver.h"
#include "GUI/ScaleformAtlas.h"
#include "ECBase/ECList.h"
#include "ECResMan/ResMan.h"

template<> std::vector<ECBase::ECString>::~vector();
template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);
template<> __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair() : first(), second() {}

template<class T>
T* ECBase::ECList<T>::GetFirst(Cursor* cursor)
{
    if (!this->empty()) {
        cursor->first = this->begin();
        cursor->second = true;
        return &*cursor->first;
    }
    cursor->second = false;
    return &unkC;
}

template<class T>
T* ECBase::ECList<T>::GetNext_0xC(Cursor* cursor)
{
    if (cursor->second) {
        ++cursor->first;
        if (cursor->first == this->end()) {
            cursor->second = false;
        } else {
            return &*cursor->first;
        }
    }
    return &unkC;
}

extern ECBase::ECString g_emptyString;

namespace ECResMan {
class NameList : public ECBase::ECList<ECBase::ECString> {
public:
    NameList(ECBase::ECString n);
    ~NameList();
};
}

namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    char pad8[0xd0 - 8];
    ScaleformAtlas atlas;
    void LoadAtlasDescriptors();
};
}

__forceinline void ListXmlNames(ECResMan::NameList& names, const ECBase::ECString& ext)
{
    ECResMan::Manager()->ListNames(&names, &g_emptyString, const_cast<ECBase::ECString*>(&ext), 0, &g_emptyString);
}

// FUNCTION: 0x00515A70
void GUI::ScaleformManager::LoadAtlasDescriptors()
{
    ECBase::ECDynArray<ECBase::ECString> atl(0);
    ECBase::ECDynArray<ECBase::ECString> ats(0);
    ECResMan::NameList names((ECBase::ECString()));
    ListXmlNames(names, L"xml");

    ECBase::ECList<ECBase::ECString>::Cursor it;
    names.GetFirst(&it);
    while (it.second) {
        ECBase::ECString* value = it.second ? &*it.first : &names.unkC;
        if (value->Find(L"atl_shared_", 0) != -1) {
            atl.InsertAt(*value, 0);
        } else {
            std::vector<ECBase::ECString>* target;
            if (value->Find(L"atl_", 0) != -1) target = &atl;
            else if (value->Find(L"ats_", 0) != -1) target = &ats;
            else goto next;
            target->push_back(*value);
        }
    next:
        names.GetNext_0xC(&it);
    }
    atlas.Clear();

    for (unsigned i = 0; i < ats.InlineSize(); ++i) {
        atlas.LoadAtlasFile(ats[i]);
    }
    for (unsigned i = 0; i < atl.InlineSize(); ++i) {
        atlas.LoadAtlasFile(atl[i]);
    }
}
