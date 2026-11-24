#include "GameModeLoadingData.h"
#include <intrin.h>

#include <map>
#include <vector>

template<> std::map<ECBase::ECString, void*>::iterator
std::map<ECBase::ECString, void*>::find(const ECBase::ECString& key);

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < size()) {
            _ReadWriteBarrier();
            return _Myfirst[i];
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
        char pad[0x2C - sizeof(std::map<ECBase::ECString, void*>)];
    };

    char pad0[0x2D0];
    std::map<ECBase::ECString, void*> areaMap;
    char padMap[0x2C - sizeof(std::map<ECBase::ECString, void*>)];
    ECBase::ECDynArray<AreaRow> addInAreaMaps;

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
