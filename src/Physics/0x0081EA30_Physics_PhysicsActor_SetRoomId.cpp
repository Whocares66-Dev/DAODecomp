class NxActor;

extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end_;
    static T s_default;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < size())
            return at(i);
        return s_default;
    }
};
}

namespace Physics {
void __cdecl SetActorRoomId(NxActor* actor, int roomId);

class IPhysicsActor {
public:
};

class Holder24;

class PhysicsActor : public IPhysicsActor {
public:
    virtual ~PhysicsActor();
    virtual void GetMemoryFootprint(int* size, int* extra);
    virtual void SetRoomId(unsigned int value);
private:
    int pad0[1];
public:
    Holder24* unk8;
    ECBase::ECDynArray<NxActor*> actors;
};

// FUNCTION: 0x0081EA30
void PhysicsActor::SetRoomId(unsigned int value)
{
    for (unsigned int i = 0; i < actors.size(); ++i) {
        SetActorRoomId(actors[i], value);
    }
}
}
