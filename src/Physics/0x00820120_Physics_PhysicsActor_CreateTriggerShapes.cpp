#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <string.h>
extern NxShape* DAT_00c319a0;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T>
class vector {
public:
    int proxy;
    T* first;
    T* last;
    T* end;

    void resize(unsigned);
    void push_back(const T*);

    __forceinline unsigned size() const {
        if (first == 0)
            return 0;
        return last - first;
    }

    __forceinline T& at(unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& operator[](unsigned i) {
        if (i < size())
            return at(i);
        return *(T*)&DAT_00c319a0;
    }
};
}
namespace Physics {
NxShapeDesc* __fastcall MakeTriggerBoxShapeDesc(NxShape* const&, float);
class Shape;
float __cdecl GetShapeVolume(Shape*);
unsigned char __cdecl GetShapeAllowEmitterSpawn(Shape*);
void* __cdecl GetShapeOwner(void*);
void __cdecl SetShapeVolume(void*, float);
void __cdecl SetShapeAllowEmitterSpawn(Shape*, unsigned char);
void __cdecl SetShapeOwner(void*, void*);
class PhysicsActor {
public:
    char pad0[0x4c];
    std::vector<NxShape*> v4C;
    std::vector<NxShape*> v5C;

    void CreateTriggerShapes(float);
};
}
extern NxShape* DAT_00c319a0;
void* operator_new(unsigned int);
// FUNCTION: 0x00820120
void Physics::PhysicsActor::CreateTriggerShapes(float margin) {
    std::vector<NxShape*>* sh = &v5C;
    unsigned count;
    if (!sh->first) count = 0; else count = sh->last - sh->first;
    for (unsigned i = 0; i < count; ++i) {
        NxShape** slot = &(*sh)[i];
        (*slot)->getActor().releaseShape(**slot);
    }
    sh->resize(0);
    unsigned count2 = v4C.size();
    unsigned i = 0; if (count2 > 0) do {
        NxShape** slot = &v4C[i];
        NxShapeDesc* desc = MakeTriggerBoxShapeDesc(*slot, margin);
        if (desc) {
            char* name = (char*)operator_new(8);
            desc->name = name;
            if (name)
                memcpy(name, "Trigger", 8);
            desc->group = 3;
            desc->mass = -1.0f;
            desc->groupsMask = (*slot)->getGroupsMask();
            desc->shapeFlags |= 7;
            NxShape* shape = (*slot)->getActor().createShape(*desc);
            NxShape* storedShape = shape;
            SetShapeVolume(shape, GetShapeVolume((Shape*)*slot));
            SetShapeOwner(shape, GetShapeOwner(*slot));
            SetShapeAllowEmitterSpawn((Shape*)shape, GetShapeAllowEmitterSpawn((Shape*)*slot));
            ((std::vector<unsigned>*)&v5C)->push_back((unsigned*)&storedShape);
            delete desc;
        }
        ++i;
    } while (i < count2);
}
