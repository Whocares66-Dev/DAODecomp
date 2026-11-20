// Candidate for 0x00636E40 CCParty::HandleMessage_ToggleFullPartySelectMessage.

void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* unkC;
    static T s_default;
    __forceinline bool Valid() const { return first != 0; }
    __forceinline unsigned int Size() const {
        return this->first == 0 ? 0 : ((int)this->last - (int)this->first) >> 2;
    }
    __forceinline bool Has(unsigned int i) const {
        return Valid() && i < Size();
    }
    __forceinline T* Ptr(unsigned int i) {
        if (Has(i))
            return &Checked(i);
        return &s_default;
    }
    __forceinline T& Checked(unsigned int i) {
        if (!(i < (unsigned int)(last - first)))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned int i) {
        T* p = Ptr(i);
        return *p;
    }
};
}

// Slots preceding CCCreature::IsDead at vtable offset 0x1D0.
#define V4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
#define V16(n) V4(n##0) V4(n##1) V4(n##2) V4(n##3)
class CCCreature {
public:
    V16(p0) V16(p1) V16(p2) V16(p3) V16(p4) V16(p5) V16(p6)
    V4(q)
    virtual int IsDead();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    char pad0[0x184];
    ECBase::ECDynArray<unsigned int> selectedIds;
    char pad1[0x234 - 0x194];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    void SelectAllControllable();
    unsigned char SetSelection(unsigned int id, unsigned char click, int arg);
    bool HandleMessage_ToggleFullPartySelectMessage(void* message);
};

// FUNCTION: 0x00636E40
bool CCParty::HandleMessage_ToggleFullPartySelectMessage(void* message)
{
    int count = 0;
    unsigned int i = 0;
    for (;;) {
        if (!activePartyIds.Has(i))
            break;
        CCCreature* creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        if (creature != 0) {
            if (!creature->IsDead())
                count++;
        }
        i++;
    }
    if ((int)selectedIds.Size() == count) {
        if (selectedIds.Has(0)) {
            this->SetSelection(selectedIds[0], 0, 1);
            return true;
        }
    } else {
        this->SelectAllControllable();
    }
    return true;
}
