extern "C" void __cdecl _invalid_parameter_noinfo();

class Stub {
public:
    void* GetAddress_0xC();
    unsigned char GetByte_0xC();
    char data[16];
};

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    vector(unsigned int);
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    void _Tidy() throw();
    void push_back(const T&);

    struct iterator {
        vector* owner;
        T* ptr;
        iterator(vector* o, T* p) : owner(o), ptr(p) {}
    };
    iterator insert(iterator, const T&);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n) : std::vector<T>(n) {}
    void ReserveIfAboveSize(unsigned int);
    ECDynArray& operator=(const std::vector<T>&);
    static T s_default;

    __forceinline unsigned int capacity() const {
        return this->first == 0 ? 0 : (unsigned int)(this->end - this->first);
    }

    __forceinline typename std::vector<T>::iterator Finish() {
        T* finish = this->last;
        if (this->first > finish)
            _invalid_parameter_noinfo();
        return typename std::vector<T>::iterator(this, finish);
    }

    __forceinline T* Fill(T* where, const T& value) {
        *where = value;
        return where + 1;
    }

    __forceinline void Append(const T& value) {
        if (size() < capacity())
            this->last = Fill(this->last, value);
        else
            this->insert(Finish(), value);
    }

    unsigned int size() const {
        return this->first == 0 ? 0 : (unsigned int)(this->last - this->first);
    }

    T& operator[](unsigned int n) {
        if (n < size()) {
            if (!(n < size()))
                _invalid_parameter_noinfo();
            return this->first[n];
        }
        return s_default;
    }
};
}

class Core {
public:
    template<class T> int VectorIndexOf(T*);
};

template<class T> class DefaultSet {
public:
    struct Cursor {
        int a, b;
        unsigned char valid;
    };
    const T& Begin(Cursor*);
    const T& Next(Cursor*);
    char pad[16];
};

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void Set(T*);
    void* GetAddress_0xC();
    char pad[12];
};
}

namespace GUI {
class DragonAgeGUISystem {
public:
    char pad[0x148];
    Stub unk148;
    void UpdateSharedMapCreatures(int, void*, float);
};
}

class CCCreature {
public:
    char pad[0xcb4];
    Stub showAsAllyOnMap;
    bool IsControlled();
    int IsHostileTo(int);
    std::vector<unsigned int> ForScript_GetPerceivedCreatureList(int);
};

class CClientExoApp {
public:
    char pad[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
    CCCreature* GetCreatureById(unsigned int);
    int GetControlledCreatureId();
    void* GetControlledCreatureArea();
};
extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    char pad0[0x234];
    ECBase::ECDynArray<unsigned int> activePartyIds;
    char pad1[0x28c - 0x244];
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> > trackedCreatures;
    char pad2[0x418 - 0x29c];
    DefaultSet<int> survivalSet;
    void UpdateHostileIndicators(float);
};

// FUNCTION: 0x00633E10
void CCParty::UpdateHostileIndicators(float dt) {
    ECBase::ECDynArray<unsigned int> tracked(0);
    SmartData::Attribute<ECBase::ECDynArray<unsigned int> >* attr = &trackedCreatures;
    ECBase::ECDynArray<unsigned int>* old =
        (ECBase::ECDynArray<unsigned int>*)((Stub*)attr)->GetAddress_0xC();
    tracked.ReserveIfAboveSize(old->size());

    ECBase::ECDynArray<unsigned int> perceived(0);
    perceived.ReserveIfAboveSize(20);
    {
        for (unsigned int i = 0; i < activePartyIds.size(); ++i) {
            CCCreature* creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
            if (creature) {
                if (!creature->IsControlled())
                    tracked.push_back(activePartyIds[i]);
                perceived = creature->ForScript_GetPerceivedCreatureList(0);
                for (unsigned int j = 0; j < perceived.size(); ++j) {
                    CCCreature* other = g_clientExoApp->GetCreatureById(perceived[j]);
                    if (creature->IsHostileTo(perceived[j]) ||
                        (other && other->showAsAllyOnMap.GetByte_0xC())) {
                        unsigned int* value = &perceived[j];
                        if (((Core*)&tracked)->VectorIndexOf(value) == -1) {
                            tracked.Append(*value);
                        }
                    }
                }
            }
        }
    }
    {
        DefaultSet<int>::Cursor cursor = {0, 0, 0};
        unsigned int value = survivalSet.Begin(&cursor);
        unsigned int id = value;
        while (cursor.valid == 1) {
            if (((Core*)&tracked)->VectorIndexOf((unsigned int*)&id) == -1) {
                if (tracked.size() < tracked.capacity())
                    tracked.last = tracked.Fill(tracked.last, value);
                else
                    tracked.insert(tracked.Finish(), id);
            }
            value = survivalSet.Next(&cursor);
            id = value;
        }
    }

    attr->Set(&tracked);
    CClientExoApp* app = g_clientExoApp;
    GUI::DragonAgeGUISystem* gui = app->guiSystem;
    if (gui && gui->unk148.GetByte_0xC() && app->GetControlledCreatureArea()) {
        unsigned int id = g_clientExoApp->GetControlledCreatureId();
        tracked.push_back(id);
        gui->UpdateSharedMapCreatures(42, &tracked, dt);
    }
}
