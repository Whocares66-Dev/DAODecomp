extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x00839220 Physics::PhysicsObject::GetMemoryFootprint.

namespace Physics {

class PhysicsActor;
class PhysicsCloth;
class PhysicsScene;

class IPhysicsObject {
public:
};

template <class T>
struct PtrVec {
    T* first;
    T* last;
    T* end;
};

}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* first;
    T* last;
    T* end;
    static T s_default;
    int size() const { return first == 0 ? 0 : last - first; }
    __forceinline unsigned Size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& at(unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T& operator[](unsigned i) {
        if (i < Size()) return at(i);
        return s_default;
    }
};
}

namespace Physics {

class PhysicsActor {
public:
    virtual ~PhysicsActor();
    virtual void GetMemoryFootprint(int* bytes, int* other) const;
};

class PhysicsObject : public IPhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void GetMemoryFootprint(int* bytes, int* other);
    virtual void vf08();
    virtual void CreateActor();
    virtual void* FindActorByLooseName(void* name);
    virtual void ReleaseActor(void* actor);
    virtual void RemoveActor(void* actor);
    virtual void CreateCloth();
    virtual void ReleaseCloth();
    virtual bool HasActorsOrCloths();

    PhysicsScene* scene;
    int unk8;
    ECBase::ECDynArray<PhysicsActor*> actors;
    int unk18;
    PtrVec<PhysicsCloth*> cloths;
    void* owner;
    int unk2C;
};

}

// FUNCTION: 0x00839220
void Physics::PhysicsObject::GetMemoryFootprint(int* bytes, int* other)
{
    int* out = bytes;
    *out = 0;
    *other = 0;
    *out += sizeof(*this);
    int n = actors.size();
    for (int i = 0; i < n; ++i) {
        int size, cur;
        actors[i]->GetMemoryFootprint(&size, &cur);
        *out = size + *out;
        *other = cur + *other;
    }
}
