// Candidate for 0x004D65A0 WorldDatabase::WorldDatabase.
// The base is ECBase::ECHashMap (as in 0x005C5D60 / 0x00878F90): a VC8 stdext::hash_map
// (0x28 bytes) plus two words its inline constructor zeroes (+0x28, +0x2C).
#include <hash_map>

namespace ECBase {
template<class K> struct ECHashParams { };

template<class K, class V, class P = ECHashParams<K> >
class ECHashMap : public stdext::hash_map<K, V> {
public:
    K defaultKey;
    V defaultValue;
    ECHashMap() { defaultKey = 0; defaultValue = 0; }
};
}

class WorldDatabase : public ECBase::ECHashMap<unsigned int, void*, ECBase::ECHashParams<unsigned int> > {
public:
    class IdPool;
    WorldDatabase();
    void CreateIdPools();

    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
};

// FUNCTION: 0x004D65A0
WorldDatabase::WorldDatabase()
{
    CreateIdPools();
}
