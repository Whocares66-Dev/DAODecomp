// Candidate for 0x006403F0 GameModeController::ShowRoofsForScene. Check: python tools/daocheck.py <this file>

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    unsigned int size();
};
}

namespace Math {
struct SineFade {
    float start;
    float target;
    float duration;
    float current;
    float saved;
    float elapsed;
    int pad18;
    unsigned char active;
    __forceinline void Set(float value) {
        float initial = current;
        start = initial; target = value; duration = 0.0f; elapsed = 0.0f;
        if (duration > 0.0f) { current = initial; active = 1; }
        else { current = value; active = 0; }
    }
};
}

void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned Size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& ElementAt(unsigned n) {
        if (!(n < Size())) _invalid_parameter_noinfo();
        return *(first+n);
    }
    __forceinline T& operator[](unsigned i) {
        if (first != 0) {
            if (i < Size()) return ElementAt(i);
        }
        return s_default;
    }
};
}

class CCPlaceable {
public:
    void UpdateDoorCollision(bool param_1);
};

struct CCArea {
    char pad0[0x690];
    ECBase::ECDynArray<unsigned int> objectIds;
};

class CClientExoApp {
public:
    int GetGameMode();
    CCArea* GetControlledCreatureArea();
    CCPlaceable* GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeController {
public:
    void ShowRoofsForScene(bool restore);
    char pad0[0xb0];
    Math::SineFade roofFade;
};

// FUNCTION: 0x006403F0
void GameModeController::ShowRoofsForScene(bool restore) {
    bool keep = restore;
    if (keep) {
        roofFade.Set(roofFade.saved);
    } else {
        roofFade.saved = roofFade.current;
        roofFade.Set(1.0f);
    }

    bool collision;
    int mode = g_clientExoApp->GetGameMode();
    if (mode == 4 || mode == 5) {
        collision = true;
        if (!keep) collision = false;
    } else {
        collision = false;
    }
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0) {
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int>& ids = area->objectIds;
        if (ids.size() > 0) {
            do {
                CCPlaceable* placeable = g_clientExoApp->GetPlaceableById(ids[i]);
                if (placeable != 0) {
                    placeable->UpdateDoorCollision(collision);
                }
                ++i;
            } while (i < ids.size());
        }
    }
}



