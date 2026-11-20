namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
    bool Unlock();
    int pad[11];
};
}

namespace std {
struct wstring { int pad[7]; };
template<class K, class V> struct map { V& operator[](const K& k); };
}

namespace Physics {

class PhysicsManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(int a);
    virtual void Unlock();
    static PhysicsManager* Get();
};

class PhysicsScene {
public:
    char pad0[4];
    Multithreading::Mutex mutex;
    std::map<std::wstring, int> map30;
};

struct GMask { unsigned b0, b1, b2, b3; };
struct ShapeDesc {
    char pad0[0x3c];
    unsigned short f3c;
    unsigned short f3e;
    char pad1[0x58 - 0x40];
    GMask gm;
};

struct ShapeProto {
    char pad0[4];
    int kind;
    char pad1[0x71 - 8];
    unsigned char flag71;
    char pad2[0x74 - 0x72];
    std::wstring key;
    char pad3[0xd0 - 0x74 - sizeof(std::wstring)];
    unsigned flagsD0;
    unsigned short d4;
};

class PhysicsParticleActor {
public:
    virtual void Slot0();
    PhysicsScene* unk4;
    bool CreateShapeDesc(void** outDesc, ShapeProto* prototype);
    bool MakeBoxShapeDesc(void** out, const void* proto);
    bool MakeSphereShapeDesc(void** out, const void* proto);
};

}

// FUNCTION: 0x0081AC50
bool Physics::PhysicsParticleActor::CreateShapeDesc(void** outDesc, ShapeProto* prototype)
{
    unk4->mutex.Lock(-1);
    Physics::PhysicsManager* pm = Physics::PhysicsManager::Get();
    pm->Lock(1);
    void** out = outDesc;
    ShapeProto* proto = prototype;
    bool r = true;
    switch (proto->kind) {
    case 2:
        r = MakeBoxShapeDesc(out, proto);
        break;
    case 1:
        r = MakeSphereShapeDesc(out, proto);
        break;
    }
    if (!r) {
        Physics::PhysicsScene* scene = unk4;
        pm = Physics::PhysicsManager::Get();
        pm->Unlock();
        scene->mutex.Unlock();
        return false;
    }
    if (proto->flag71 == 1) {
        PhysicsScene* s = unk4;
        int v = s->map30[proto->key];
        ShapeDesc* d = (ShapeDesc*)*out;
        d->f3e = (unsigned short)v;
    }
    if (proto->flagsD0 != 0) {
        ShapeDesc* d = (ShapeDesc*)*out;
        GMask m = d->gm;
        m.b0 |= proto->flagsD0;
        m.b1 = 0; m.b2 = 0; m.b3 = 0;
        d->gm = m;
    }
    ((ShapeDesc*)*out)->f3c = proto->d4;
    Physics::PhysicsScene* scene = unk4;
    pm = Physics::PhysicsManager::Get();
    pm->Unlock();
    scene->mutex.Unlock();
    return true;
}
