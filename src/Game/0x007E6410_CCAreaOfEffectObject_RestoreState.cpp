namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

namespace std {
class vector {
public:
    int pad[4];
    void push_back(void* value);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int FindOrAppend(unsigned int* value);
};
}

class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};

class CCObject {
public:
    char pad0[0xb98];
    std::vector vecA;
    ECBase::ECDynArray<int> dynB;
    void AddAttachedObject(unsigned int objectId);
};

class CClientExoApp {
public:
    CCObject* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCAreaOfEffectObject {
public:
    char pad0[4];
    SmartData::Attribute attr;
    char pad1[0x118 - 5];
    unsigned int creatureId;
    char pad2[0x4c4 - 0x11c];
    int placeAtOwnerPending;
    void RestoreState();
};

// FUNCTION: 0x007E6410
void CCAreaOfEffectObject::RestoreState()
{
    unsigned int key;
    if (this->creatureId != 0xffffffff) {
        CCObject* obj = g_clientExoApp->GetCreatureById(this->creatureId);
        if (obj != 0) {
            key = this->attr.Get();
            int idx = ((Core*)&obj->vecA)->VectorIndexOf(&key);
            if (idx == -1) {
                obj->vecA.push_back(&key);
            }
            obj->AddAttachedObject(this->attr.Get());
            key = this->attr.Get();
            obj->dynB.FindOrAppend(&key);
            this->placeAtOwnerPending = 1;
        }
    }
}
