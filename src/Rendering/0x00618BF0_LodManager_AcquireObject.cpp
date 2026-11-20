namespace std {
template<class K, class V> struct map {
    V* at(const K& key);
};
template<class K, class V> __declspec(noinline) V* map<K, V>::at(const K& key)
{
    return (V*)((char*)this + (int)key);
}
}

class Stub {
public:
    void Reset_Id_0x00_Floats_0x08_0x0C();
    bool IsIdSet_0x00();
};

__declspec(noinline) void Stub::Reset_Id_0x00_Floats_0x08_0x0C()
{
    unsigned int* p = (unsigned int*)this;
    p[0] = 0;
    p[2] = 0;
    p[3] = 0;
}

__declspec(noinline) bool Stub::IsIdSet_0x00()
{
    return *(unsigned int*)this != 0;
}

struct LodEntry : Stub {
    unsigned int id;
    int count;
    float dist;
};

struct LodBuf : Stub {
    unsigned int id;
    int count;
    int pad0;
    float dist;
};

class LodBand {
public:
    char pad0[0x1c];
    std::map<unsigned int, LodEntry> entries;
    void Add(const void* entry);
    void RemoveObject(unsigned int id, unsigned char notify);
};

class GameObj {
public:
    char pad0[0x240];
    int state;
    float radius;
};

class CClientExoApp {
public:
    GameObj* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class LodManager {
public:
    char pad0[0x5c];
    LodBand bands[3];
    virtual ~LodManager();
    virtual bool AcquireObject(unsigned int level, unsigned int id);
    virtual void ReleaseObject(unsigned int level, unsigned int id);
};

// FUNCTION: 0x00618BF0
bool LodManager::AcquireObject(unsigned int level, unsigned int id)
{
    bool result = false;
    unsigned int id_00 = id;
    if (level <= 2 && id_00 != 0xffffffff) {
    {
        LodBand* band = (LodBand*)((char*)this + 0x5c + (level * 16 - level) * 4);
        GameObj* obj = g_clientExoApp->GetObjectById(id_00);
        if (obj != 0 && obj->state < 2) {
            LodEntry* e = band->entries.at(id);
            if (!e->IsIdSet_0x00()) {
                LodBuf buf;
                buf.Reset_Id_0x00_Floats_0x08_0x0C();
                buf.dist = obj->radius;
                buf.id = id_00;
                buf.count = 1;
                band->Add(&buf);
                result = true;
            } else {
            e->count = e->count + 1;
            result = true;
            }
        } else {
        band->RemoveObject(id_00, 1);
        }
    }
    }
    return result;
}
