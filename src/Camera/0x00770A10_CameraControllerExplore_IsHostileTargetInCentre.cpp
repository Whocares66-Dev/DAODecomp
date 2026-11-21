#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    explicit vector(unsigned int count);
    ~vector() { _Tidy(); }
    unsigned int size();
    inline unsigned int inline_size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    inline T& operator[](unsigned int i) {
        if (i < inline_size())
            return checked(i);
        return *(T*)&DAT_00c37a84;
    }
    __forceinline T& checked(unsigned i) { if (!(i < inline_size())) _invalid_parameter_noinfo(); return first[i]; }
    inline T& at_unchecked(unsigned int i) { return checked(i); }
    void _Tidy() throw();
    void push_back(const T& value);
};
}

extern void* DAT_00c37a84;

class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};

struct RectI {
    int left;
    int top;
    int right;
    int bottom;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    void* GetClientRect(RectI* out);
};

class GroupHostility {
public:
    int IsCreatureHostile(void* first, void* second);
};

class WorldObject;
class Vec4;

class EffectsSub {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68();
    virtual bool IsActive();
};

class CCCombatData { public: int unk0; unsigned attackTargetId; };
class CCCreature {
public:
    char pad0[0x70];
    EffectsSub fx;
    int pad74[(0xc60-0x74)/4];
    CCCombatData* combatData;
};

class CClientExoApp {
public:
    char pad0[0x1b0];
    GroupHostility* groupHostility;
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
unsigned char IsObjectOnScreen(WorldObject* object, const Vec4* offset, int marginX, int marginY);

class CameraControllerExplore {
public:
    bool IsHostileTargetInCentre(void* leader, void* partyList);
};

// FUNCTION: 0x00770A10
bool CameraControllerExplore::IsHostileTargetInCentre(void* leader, void* partyList)
{
    static float s_hostileInCentreMarginFraction = 0.5f;
    bool result = false;
    GroupHostility* gh = g_clientExoApp->groupHostility;
    if (gh != 0) {
        std::vector<unsigned int> ids(0);
        std::vector<unsigned int>* party = (std::vector<unsigned int>*)partyList;
        for (unsigned int i = 0; i < party->size(); ++i) {
            CCCreature* creature = *(CCCreature**)(*party)[i]; unsigned id = creature->combatData->attackTargetId;
            if (((Core*)&ids)->VectorIndexOf<unsigned int>(&id) == -1) {
                ids.push_back(id);
            }
        }
        RectI rect;
        EclipseGame::Get()->GetClientRect(&rect);
        float frac = s_hostileInCentreMarginFraction;
        int marginX = (int)(rect.right * frac);
        int marginY = (int)(rect.bottom * frac);
        for (unsigned int k = 0; k < ids.inline_size(); ++k) {
            CCCreature* creature = g_clientExoApp->GetCreatureById(ids[k]);
            if (creature != 0 && creature->fx.IsActive() &&
                gh->IsCreatureHostile(leader, creature) != 0 &&
                IsObjectOnScreen((WorldObject*)creature, 0, marginX, marginY)) {
                result = true;
                break;
            }
        }
    }
    return result;
}

