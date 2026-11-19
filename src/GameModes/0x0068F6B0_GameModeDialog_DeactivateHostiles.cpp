// Candidate for 0x0068F6B0 GameModeDialog::DeactivateHostiles. Check: python tools/daocheck.py <this file>

namespace std {
template<class T> class _Tree_iterator { public: T* _Ptr; int _unk; };
template<class A, class B> struct pair {
    A first;
    B second;
    pair();
};
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class Stub {
public:
    char GetByte_0xC();
};

#define G4(p) virtual int p##_0(); virtual int p##_1(); virtual int p##_2(); virtual int p##_3();
#define G16(p) G4(p##a) G4(p##b) G4(p##c) G4(p##d)

class CCIface {
public:
    G16(i0) G4(i1a) G4(i1b)
    virtual bool i1c_0();
    virtual bool i1c_1();
    virtual bool i1c_2();
    virtual bool i1c_3();
    G4(i1d)
};

class CCObject {
public:
    G16(o0) G16(o1) G16(o2) G16(o3) G16(o4)
    virtual int o5a_0(int);
    virtual int o5a_1();
    virtual int o5a_2();
    virtual int o5a_3();
    G4(o5b) G4(o5c) G4(o5d)
    G16(o6)
    G16(o7)
    char pad0[0x70 - 4];
    CCIface iface70;
};

namespace ECBase {
template<class T> class ECList {
public:
    void* GetNext_0xC(void* iterator);
};
}

class ClientAIMaster : public ECBase::ECList<int> {
public:
    void* ListFrontOrDefault(void* pair);
};

class CClientExoApp {
public:
    char pad0[0xc4];
    ClientAIMaster* clientAIMaster;
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeDialog {
public:
    char pad0[0x1b8];
    std::vector<void*> deactivatedHostiles;

    void DeactivateHostiles();
};

// FUNCTION: 0x0068F6B0
void GameModeDialog::DeactivateHostiles()
{
    ClientAIMaster* list = g_clientExoApp->clientAIMaster;
    std::pair<std::_Tree_iterator<int>, bool> it;
    unsigned int* p = (unsigned int*)list->ListFrontOrDefault(&it);
    unsigned int id = *p;
    while (it.second) {
        CCObject* obj = (CCObject*)g_clientExoApp->GetObjectById(id);
        p = (unsigned int*)list->GetNext_0xC(&it);
        id = *p;
        if (obj != 0 && obj->o0b_0() != 0) {
            CCObject* piVar5 = (CCObject*)obj->o0b_0();
            if (piVar5->o7b_0() == 0) {
                int iVar4 = obj->o0b_0();
                char c = ((Stub*)(iVar4 + 0x4e8))->GetByte_0xC();
                if (c != 0 && obj->iface70.i1c_3() != 0) {
                    obj->o5a_0(0);
                    void* attr = ((SmartData::Attribute*)((char*)obj + 4))->Get();
                    this->deactivatedHostiles.push_back(attr);
                }
            }
        }
    }
}
