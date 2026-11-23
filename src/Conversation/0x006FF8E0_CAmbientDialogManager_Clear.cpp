#include <hash_map>
#define DAO_ADOPT_AREA_LOAD_TYPES
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "AmbientDialogEntry.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#undef DAO_ADOPT_AREA_LOAD_TYPES

class Conversation {
public:
    bool HasParticipant(unsigned int objectId);
};



namespace ECBase {
template<class K, class V>
class ECHashMap : public stdext::hash_map<K, V> {
public:
    typedef stdext::hash_map<K, V> Map;

    K defaultKey;
    V defaultValue;

    struct iterator {
        typename Map::iterator position;
        bool valid;

        iterator() : valid(false) {}

        __forceinline V& Value(ECHashMap* parent) const {
            return valid ? position->second : parent->defaultValue;
        }
        __forceinline const K& Key(ECHashMap* parent) const {
            return valid ? position->first : parent->defaultKey;
        }
        __forceinline void Next(ECHashMap* parent) {
            if (valid) {
                ++position;
                if (position == parent->end()) valid = false;
            }
        }
    };
    __forceinline bool First(iterator& it) {
        if (this->empty()) {
            it.valid = false;
            return false;
        }
        it.position = this->begin();
        it.valid = true;
        return true;
    }
};
}

class CAmbientDialogManager {
public:
    int unk0;
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry*> entries;

    void EndEntry(unsigned int id, bool flag);
    void Clear(unsigned int objectId, bool all, bool flag);
};

// FUNCTION: 0x006FF8E0
void CAmbientDialogManager::Clear(unsigned int objectId, bool all, bool flag)
{
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry*>::iterator it;
    if (entries.First(it)) {
        do {
            AmbientDialogEntry* entry = it.Value(&entries);
            unsigned int id = it.Key(&entries);
            it.Next(&entries);
            if (all || objectId == id ||
                (entry && entry->conversation->HasParticipant(objectId))) {
                EndEntry(id, flag);
            }
        } while (it.valid);
    }
}
