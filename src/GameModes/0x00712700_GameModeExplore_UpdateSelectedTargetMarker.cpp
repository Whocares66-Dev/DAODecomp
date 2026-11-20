#include <windows.h>

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class CCCreature;

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int i)
    {
        if (i < size())
            return first[i];
        return (T&)ECBase::ECDynArray<CCCreature*>::s_default;
    }
    int proxy;
    T* first;
    T* last;
    T* end;
};
}

class CCCreature {
public:
    void SetCursorTargeted(bool targeted);
};

class CCParty {
public:
    void GetSelectionFiltered(unsigned int flags, std::vector<void*>* out);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    void UpdateSelectedTargetMarker();
    int AttackTarget(void* target);
};

struct SelBox { int pad; std::vector<void*> v; SelBox() : v(0) {} };

// FUNCTION: 0x00712700
void GameModeExplore::UpdateSelectedTargetMarker()
{
    static int s_markedTargetId;
    int id = -1;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        SelBox box;
        std::vector<void*>& sel = box.v;
        party->GetSelectionFiltered(0x80, &sel);
        if (sel.size() != 0) {
            id = AttackTarget(sel[0]);
            for (unsigned int i = 1; i < sel.size(); ++i) {
                if (id != AttackTarget(sel[i]))
                    id = -1;
            }
        }
    }
    if (s_markedTargetId != id) {
        CCCreature* oldCreature = (CCCreature*)g_clientExoApp->GetCreatureById(s_markedTargetId);
        CCCreature* newCreature = (CCCreature*)g_clientExoApp->GetCreatureById(id);
        if (newCreature != 0)
            newCreature->SetCursorTargeted(true);
        if (oldCreature != 0)
            oldCreature->SetCursorTargeted(false);
        s_markedTargetId = id;
    }
}
