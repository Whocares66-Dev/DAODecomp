#include "ECResMan/ResMan.h"
#include "ECResMan/ResourceSource.h"
#include "ECBase/ECString.h"
#include "StringMap.h"

namespace stdext {
size_t hash_value(const ECBase::ECString& key);
}

namespace ECResMan {
struct RimState {
    int priority;
    int state;
    unsigned int size;
};
union RimLoadFlag {
    bool loadDone;
    unsigned int word;
};
struct RimEntry {
    ResourceSource* source;
    RimState meta;
    RimLoadFlag loadFlag;
};
}

typedef StringMap<ECResMan::RimEntry, ECBase::ECString> RimMapType;
template<class T, class K>
__declspec(noinline) typename StringMap<T, K>::Cursor StringMap<T, K>::FUN_004C5BF0(const K& key)
{
    typename Map::iterator it = map.find(key);
    return Cursor(it, it != map.end());
}
template<> ECResMan::RimEntry& stdext::hash_map<ECBase::ECString, ECResMan::RimEntry>::operator[](const ECBase::ECString&);

// FUNCTION: 0x004C7B00
bool ECResMan::ResMan::RegisterRim(ResourceSource* source, const ECBase::ECString* name, int priority, unsigned int flag)
{
    bool result = false;
    ECBase::ECString lowered;
    name->ToLowerAscii(lowered);
    Multithreading::Mutex* mutex = &rimMutex;
    if (mutex->Lock(-1)) {
        RimMapType* map = reinterpret_cast<RimMapType*>(&rimMap);
        RimMapType::Cursor cur = map->FUN_004C5BF0(lowered);
        bool replace = true;
        if (cur.second == true) {
            const RimEntry& existing = cur.first->second;
            if ((unsigned char)source->ComesBefore(existing.source) != 0
                || existing.meta.state == 2
                || existing.meta.state == 1) {
                replace = false;
            }
        }
        if (replace) {
            struct PadFlag {
                int unused;
                RimLoadFlag lf;
            } pf;
            pf.lf.loadDone = false;
            RimState st;
            st.state = 0;
            st.priority = priority;
            st.size = flag;
            RimEntry& e = map->map[lowered];
            unsigned int copyWord = static_cast<volatile unsigned int&>(pf.lf.word);
            _ReadWriteBarrier();
            e.source = source;
            _ReadWriteBarrier();
            e.meta = st;
            e.loadFlag.word = copyWord;
            result = true;
        }
        mutex->Unlock();
    }
    return result;
}
