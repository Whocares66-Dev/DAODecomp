// Candidate for 0x00839DA0 Physics::PhysicsObject::CreateActor.

void* operator_new(unsigned int size);

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    T* end;
    static T s_default;
    void push_back(const T& v);
    __forceinline unsigned size() const { if (first == 0) return 0; return last - first; }
    __forceinline T& at(unsigned i) const { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) const { if (i < size()) return at(i); return s_default; }
};
}

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
    int GetPlaceableById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace Physics {

class PhysicsActor;
class PhysicsCloth;
class RigidBodyPrototype;

class ShapePrototype {
public:
    int unk0;
    int kind;
};

class PhysicsScene {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual bool vf78();
};

class PhysicsOwner {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* FindActorBySimulatableNodeName(void* arg);
    virtual void vf1C();
    virtual unsigned int vf20();
};

class RigidBodyPrototype {
public:
    char pad0[8];
    std::vector<ShapePrototype*> shapes;
    char pad1[0x50 - 8 - 12];
    int state;
    char pad2[0x60 - 0x54];
    int field60;
};

class PhysicsActor {
public:
    char pad0[0xcc];
    PhysicsActor(int a, int b);
    void Create(RigidBodyPrototype* desc, void* a, int b, int c);
};

class PhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void GetMemoryFootprint();
    virtual void vf08();
    virtual PhysicsActor* CreateActor(RigidBodyPrototype* desc, int param2, bool flag);
    PhysicsScene* scene;
    std::vector<unsigned int> actors;
    char pad18[0x14];
    PhysicsOwner* owner;
};

}

namespace Physics {
__forceinline PhysicsActor* FinishCreateActor(unsigned int actorHandle, PhysicsObject* self, RigidBodyPrototype* prototype, int param2, bool flag)
{
    PhysicsActor* const actor = (PhysicsActor*)actorHandle;
    int type;
    if (flag) {
        type = 5;
    } else {
        type = prototype->field60;
        if (self->owner != 0) {
            if (g_clientExoApp != 0) {
                unsigned int id = self->owner->vf20();
                if (g_clientExoApp->GetCreatureById(id) != 0)
                    type = 3;
                else if (g_clientExoApp->GetPlaceableById(id) != 0)
                    type = 8;
            }
        }
    }

    void* ppu;
    if (self->owner != 0)
        ppu = self->owner->FindActorBySimulatableNodeName((void*)param2);
    else
        ppu = 0;

    actor->Create(prototype, ppu, type, 0);
    self->actors.push_back(actorHandle);
    return actor;
}
}

// FUNCTION: 0x00839DA0
Physics::PhysicsActor* Physics::PhysicsObject::CreateActor(Physics::RigidBodyPrototype* desc, int param2, bool flag)
{
    PhysicsObject* self = this;
    RigidBodyPrototype* prototype = desc;
    bool skip = false;
    if (prototype->state == 2 && self->scene->vf78()) {
        unsigned int n = prototype->shapes.size();
        unsigned int i = 0;
        if (n > 0) {
            do {
                ShapePrototype** p = &prototype->shapes[i];
                if ((*p)->kind == 6) {
                    skip = true;
                    break;
                }
                i = i + 1;
            } while (i < n);
        }
        if (!skip)
            prototype->state = 1;
    }

    PhysicsActor* const actor = new PhysicsActor((int)self, (int)self->scene);

    return FinishCreateActor((unsigned int)actor, self, prototype, param2, flag);
}


