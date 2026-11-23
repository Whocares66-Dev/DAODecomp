#include "GameModeLoadingData.h"
#include <intrin.h>

void __cdecl _invalid_parameter_noinfo();

namespace std {

template<class K, class V> class map {
public:
    struct iterator {
        const map* _Mycont;
        void* _Ptr;

        iterator() {}
        iterator(const map* c, void* p) : _Mycont(c), _Ptr(p) {}

        bool operator==(const iterator& rhs) const {
            if (_Mycont == 0 || _Mycont != rhs._Mycont) {
                _invalid_parameter_noinfo();
            }
            return _Ptr == rhs._Ptr;
        }
        bool operator!=(const iterator& rhs) const {
            return !(*this == rhs);
        }
    };

    int unk0;
    void* head;
    char pad[0x24];

    iterator find(const K& key);
    iterator end() const {
        return iterator(this, head);
    }
};

template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* endCap;
    static T s_default;

    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }

    T& operator[](unsigned int i) {
        if (i < size()) {
            _ReadWriteBarrier();
            return first[i];
        }
        return s_default;
    }
};

}

class CClientExoApp {
public:
    void SetGameMode(int mode, int force, void* data);
};
extern CClientExoApp* g_clientExoApp;

class CCModule {
public:
    struct AreaRow {
        std::map<ECBase::ECString, void*> areas;
    };

    char pad0[0x2D0];
    std::map<ECBase::ECString, void*> areaMap;
    std::vector<AreaRow> addInAreaMaps;

    bool ForScript_DoAreaTransition(ArrivalPoint* arrival);
};

// FUNCTION: 0x00600A40
bool CCModule::ForScript_DoAreaTransition(ArrivalPoint* arrival)
{
    bool found = false;
    if (areaMap.find(arrival->areaTag) == areaMap.end()) {
        for (unsigned int i = 0; i < addInAreaMaps.size(); ++i) {
            AreaRow& row = addInAreaMaps[i];
            if (row.areas.find(arrival->areaTag) != row.areas.end()) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }
    GameModeLoadingData* data = new GameModeLoadingData(7, arrival);
    g_clientExoApp->SetGameMode(9, 1, data);
    return true;
}
