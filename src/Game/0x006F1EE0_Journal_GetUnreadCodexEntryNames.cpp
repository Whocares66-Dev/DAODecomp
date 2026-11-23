#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace ECBase {

template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline unsigned int _Size() const {
        return this->_Myfirst == 0 ? 0 : static_cast<unsigned int>(this->_Mylast - this->_Myfirst);
    }

    __forceinline T& operator[](unsigned int index) {
        if (index < this->_Size())
            return std::vector<T>::operator[](index);
        return s_default;
    }
};
}

namespace SmartData {
struct NoMemberLookup;
struct IndexedPointerMemberLookup;

template<class T, class Lookup = NoMemberLookup> class Attribute {
public:
    int pad0[3];
    T value;
    T& Get();
};

template<> class Attribute<bool> {
public:
    int pad0[3];
    bool value;
    __declspec(noinline) bool Get() const { return value; }
};
}

class CodexEntry {
public:
    char pad0[0x58];
    SmartData::Attribute<ECBase::ECString> resRef;
    char pad80[0xd4 - 0x80];
    SmartData::Attribute<bool> updated;
};

class CodexGroup {
public:
    char pad0[0x9c];
    SmartData::Attribute<ECBase::ECDynArray<CodexEntry*>, SmartData::IndexedPointerMemberLookup> entries;
};

class Journal {
public:
    char pad0[0xbc];
    SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup> codexGroups;
    void GetUnreadCodexEntryNames(std::vector<ECBase::ECString>& outNames);
};

// FUNCTION: 0x006F1EE0
void Journal::GetUnreadCodexEntryNames(std::vector<ECBase::ECString>& outNames)
{
    ECBase::ECDynArray<CodexGroup*>& groups = codexGroups.Get();
    for (unsigned int i = 0; i < groups.size(); ++i) {
        ECBase::ECDynArray<CodexEntry*>& entries = groups[i]->entries.Get();
        for (unsigned int j = 0; j < entries.size(); ++j) {
            if (entries[j]->updated.Get())
                outNames.push_back(entries[j]->resRef.Get());
        }
    }
}

