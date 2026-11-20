namespace Core {
class DynArray {
public:
    int pad[4];
    void GetVectorRange(void* outBegin, void* outEnd);
};
}

namespace Physics {
class PhysicsObject {
public:
    virtual ~PhysicsObject();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void vf54(); virtual void vf58(); virtual void vf5C(); virtual void vf60();
    virtual void vf64(); virtual void vf68();
    virtual void SetRoomId(int roomId);
};
}

namespace Graphics {
class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void vf54(); virtual void vf58(); virtual void vf5C(); virtual void vf60();
    virtual void vf64(); virtual void vf68(); virtual void vf6C(); virtual void vf70();
    virtual void vf74(); virtual void vf78(); virtual void vf7C(); virtual void vf80();
    virtual void vf84(); virtual void vf88(); virtual void vf8C(); virtual void vf90();
    virtual void vf94();
    virtual void SetRoomId(int roomId);
};
}

namespace GraphicsStructures {
class Object;

class Dependency {
public:
    virtual ~Dependency();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14();
    virtual char vf18();
private:
    int pad4[(0x2C - 4) / 4];
public:
    struct OwnerRef {
        int pad0[2];
        Graphics::IBaseObject base;
    };
    OwnerRef* owner;
};

class Object {
public:
    void SetRoomId(int roomId);
private:
    int pad0[0x1B4 / 4];
    Physics::PhysicsObject* physicsObject;
    int pad1[(0x25C - 0x1B8) / 4];
    Core::DynArray dependents;
};
}

// stand-in body for the callee (noinline, so it is not expanded into the caller).
// Only its register behaviour is wanted here: the real body is not known.

namespace Core {
__declspec(noinline) void DynArray::GetVectorRange(void* outBegin, void* outEnd) {
    int* b = (int*)pad[0];
    int* e = (int*)pad[1];
    int n = 0;
    for (int* p = b; p != e; ++p) n += *p;
    *(int*)outBegin = (int)b + n * 0;
    *(int*)outEnd = (int)e;
}
}

// FUNCTION: 0x00548DD0
void GraphicsStructures::Object::SetRoomId(int roomId)
{
    GraphicsStructures::Dependency** begin;
    GraphicsStructures::Dependency** end;
    GraphicsStructures::Object* self = this;
    self->dependents.GetVectorRange(&begin, &end);
    for (; begin != end; ++begin) {
        if ((*begin)->vf18() == 1) {
            (*begin)->owner->base.SetRoomId(roomId);
        }
    }
    if (self->physicsObject == 0)
        return;
    self->physicsObject->SetRoomId(roomId);
}
