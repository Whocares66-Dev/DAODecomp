
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
namespace std {
template<class T> class vector {
public:
    int pad[4];
    void push_back(void* value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(void* source);
};
}

namespace Stub {
class Addr {
public:
    void* GetAddress_0xC();
};
}

class CCParty {
public:
    char pad0[0x28c];
    Stub::Addr trackedCreatures;
};

class ExploredAreaMap {
public:
    void UpdateMapNoteVisibility();
    void RequestMaskRepaint();
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetControlledCreatureId();
    void* GetControlledCreatureArea();
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class DragonAgeGUISystem {
public:
    void UpdateSharedMapCreatures(int sceneId, void* creatureVector, float dt);
};

class GUIScene {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void OnShow();
};

class GUIMap : public GUIScene {
public:
    virtual void OnShow();
};
}

// FUNCTION: 0x0072F410
void GUI::GUIMap::OnShow()
{
    GUIScene::OnShow();
    CCParty* party = g_clientExoApp->GetParty();
    ECBase::ECDynArray<void*> tracked(party->trackedCreatures.GetAddress_0xC());
    int id = g_clientExoApp->GetControlledCreatureId();
    tracked.push_back(&id);
    GUI::DragonAgeGUISystem* sys = *(GUI::DragonAgeGUISystem**)((char*)this + 0xb8);
    void* area = g_clientExoApp->GetControlledCreatureArea();
    if (sys != 0 && area != 0) {
        sys->UpdateSharedMapCreatures(0xf, &tracked, -1.0f);
    }
    if (area != 0) {
        ExploredAreaMap* m = *(ExploredAreaMap**)((char*)area + 0x4f8);
        if (m != 0) {
            m->UpdateMapNoteVisibility();
            m->RequestMaskRepaint();
        }
    }
}

