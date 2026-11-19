// Candidate for 0x006355A0 CCParty::AppendToSelection.

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace Core {
class Helper {
public:
    template<class T> int VectorIndexOf(T* value);
};
}

namespace std {
template<class T> struct vector {
    int pad[4];
    void push_back(const T& v);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class VObj194 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
};

class CCParty {
public:
    int pad0[0x184 / 4];
    std::vector<unsigned int> selectedIds;
    VObj194 obj194;
    bool AppendToSelection(unsigned int id, int unused);
};

// FUNCTION: 0x006355A0
bool CCParty::AppendToSelection(unsigned int id, int unused)
{
    unsigned int creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        Core::Helper* h = (Core::Helper*)&selectedIds;
        if (h->VectorIndexOf<unsigned int>(&id) == -1) {
            selectedIds.push_back(id);
        }
        Stub* s = (Stub*)&obj194;
        void* arr = s->GetAddress_0xC();
        Core::Helper* h2 = (Core::Helper*)arr;
        if (h2->VectorIndexOf<unsigned int>(&creature) == -1) {
            ((std::vector<unsigned int>*)arr)->push_back(creature);
        }
        obj194.Slot9();
        return true;
    }
    return false;
}
