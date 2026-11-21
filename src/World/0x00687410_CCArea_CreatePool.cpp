#include <crtdbg.h>
#include <stdlib.h>
#include <yvals.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wstring();
    ~wstring();

    wchar_t buffer[8];
    unsigned int unk10[3];
};

template<class T>
class vector {
public:
    explicit vector(unsigned int count);
    unsigned int size() const;

    __forceinline unsigned int length() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }

    __forceinline T& operator[](unsigned int i) {
        _SCL_SECURE_VALIDATE_RANGE(i < length());
        return first[i];
    }

    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    static T s_default;
};

template<class T>
__forceinline T& GetElementOrDefault(std::vector<T>& values, unsigned int i) {
    if (i < values.length())
        return values[i];
    return ECDynArray<T>::s_default;
}
}

namespace stdext {
template<class K, class V>
class hash_map {
public:
    unsigned int count(const K& key) const;
    int pad0[0x48 / 4];
};
}

template<class T>
class StringMap {
public:
    unsigned char Insert(const std::wstring& key, const T& value);
    stdext::hash_map<std::wstring, T> map;
};

class ResRef {
public:
    void ToString(std::wstring& outString);
};

class CClientExoApp {
public:
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

typedef std::vector<unsigned int> CreaturePool;

class CCArea {
public:
    char pad0[0x1d0];
    StringMap<CreaturePool*> creaturePool;

    bool CreatePool(ResRef* name, unsigned int size);
};

static __forceinline void PutPool(StringMap<CreaturePool*>& pools,
                                  const std::wstring& key, CreaturePool* value) {
    CreaturePool* pool = value;
    for (unsigned int i = 0; i < pool->size(); ++i)
        ECBase::GetElementOrDefault(*pool, i) = 0xffffffffu;
    pools.Insert(key, value);
}

// FUNCTION: 0x00687410
bool CCArea::CreatePool(ResRef* name, unsigned int size)
{
    if (g_clientExoApp->GetGameMode() == 9 && size != 0 && size <= 50) {
        std::wstring key;
        name->ToString(key);
        StringMap<CreaturePool*>& pools = creaturePool;
        if (static_cast<unsigned char>(pools.map.count(key)) == 0) {
            CreaturePool* pool = new CreaturePool(size);
            PutPool(pools, key, pool);
            return true;
        }
    }
    return false;
}
