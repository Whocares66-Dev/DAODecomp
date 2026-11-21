#include <string.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

class CCArea;

class CClientExoApp {
public:
    unsigned GetAreaById(unsigned id);
};

extern CClientExoApp* g_clientExoApp;

namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    unsigned size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& operator[](unsigned index) {
        if (index >= size()) {
            _invalid_parameter_noinfo();
        }
        return first[index];
    }
};
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline T& operator[](unsigned index) {
        if (index < this->size()) {
            return std::vector<T>::operator[](index);
        }
        return s_default;
    }

    __forceinline T* At(unsigned index) {
        return &(*this)[index];
    }
};
}

class CSAreaList {
public:
    struct Entry {
        unsigned id;
        char pad4[0x44];
    };

    int pad0[0x2d];
    ECBase::ECDynArray<Entry> entries;

    CCArea* GetAreaById(unsigned areaId);
};

// FUNCTION: 0x006FA790
CCArea* CSAreaList::GetAreaById(unsigned areaId)
{
    char key[8];
    memcpy(key, &areaId, sizeof(areaId));
    unsigned keyId;
    memcpy(&keyId, key, sizeof(keyId));
    CClientExoApp* app = g_clientExoApp;
    for (unsigned i = 0; i < entries.size(); ++i) {
        // At performs a checked lookup even when its result is discarded.
        (void)entries.At(i);
        if (entries[i].id == keyId) {
            CCArea* area = reinterpret_cast<CCArea*>(app->GetAreaById(entries[i].id));
            if (area) {
                return area;
            }
        }
    }
    return 0;
}
