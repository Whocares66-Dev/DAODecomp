#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_NxMat34_header_collision
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned size();
    T& operator[](unsigned i) { unsigned n = first == 0 ? 0 : (unsigned)(last-first); if (!(i < n)) _invalid_parameter_noinfo(); return first[i]; }
};
}

namespace Physics {

class PhysicsActor {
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
    virtual unsigned int vf4C();
    virtual void* vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(PhysicsActor* a, int b);
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C(int a, PhysicsActor* b, float* c);
    virtual NxActor* GetNxActor(unsigned a);
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C(unsigned int* f);
    virtual void vf90(unsigned int* f);
};

struct ShapeRef { NxShape* ptr; };
class PhysicsObject {
public:
    virtual ~PhysicsObject();
    int unk4;
    std::vector<unsigned int> actors;
    struct ShapeRef FindShapeByName(void* name);
};

class PhysicsCloth {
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
    virtual void SetGroupsMask(unsigned int mask);
    void AttachToShapes();

    void* description;
    void* meshData;
    PhysicsObject* physicsObject;
    void* scene;
    void* simulatableNode;
    NxCloth* nxCloth;
};

}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

struct Elem {
    int type;
    int arg;
    void* name;
    int pad[6];
    int f24;
    float vec[4];
};

struct ElemVec {
    int unk0;
    Elem* first;
    Elem* last;
    Elem& operator[](unsigned i) { unsigned n = first == 0 ? 0 : (unsigned)(last-first); if (!(i < n)) _invalid_parameter_noinfo(); return first[i]; }
};

struct MeshDesc {
    int pad0[0x36];
    ElemVec elems;
};

extern int DAT_00C39AAC;
namespace Physics { float* __cdecl ToNxVec3FromVector4(float* dst, const float* vector4); }

__forceinline Elem& GetElement(ElemVec* ev, unsigned i) {
    unsigned n = ev->first == 0 ? 0 : (unsigned)(ev->last - ev->first);
    if (i < n) return (*ev)[i];
    return *(Elem*)&DAT_00C39AAC;
}
__forceinline Physics::PhysicsActor*& GetActor(std::vector<unsigned>* vec, unsigned i) {
    unsigned n = vec->first == 0 ? 0 : (unsigned)(vec->last - vec->first);
    if (i < n) return (Physics::PhysicsActor*&)(*vec)[i];
    return ECBase::ECDynArray<Physics::PhysicsActor*>::s_default;
}
// FUNCTION: 0x008304F0
void Physics::PhysicsCloth::AttachToShapes()
{
    PhysicsCloth* self = this;
    ElemVec* ev = &((MeshDesc*)self->description)->elems;
    unsigned flagsA = 0;
    unsigned flagsB = 0;
    PhysicsActor* shapeA = 0;
    float vecA[3];
    unsigned count;
    if (ev->first == 0) count = 0;
    else count = (unsigned)(ev->last - ev->first);
    unsigned i = 0;
    if (count > 0) {
        do {
            Elem* e = &GetElement(ev, i);
            if (e->type == 1) {
                std::vector<unsigned int>* vec = &((PhysicsObject*)self->physicsObject)->actors;
                unsigned j = 0;
                unsigned n = vec->size();
                if (n > 0) {
                    do {
                        Physics::PhysicsActor** pa = &GetActor(vec, j);
                        NxActor* actor = (*pa)->GetNxActor(0);
                        int iter = 1;
                        while (actor != 0) {
                            unsigned k = 0;
                            if (actor->getNbShapes() > 0) {
                                unsigned cnt;
                                do {
                                    NxShape*const* arr = actor->getShapes();
                                    NxShape* p1 = arr[k];
                                    self->nxCloth->attachToShape(p1, e->arg);
                                    NxGroupsMask flags1 = p1->getGroupsMask();
                                    flags1.bits0 |= 0x800000;
                                    p1->setGroupsMask(flags1);
                                    ++k;
                                    cnt = actor->getNbShapes();
                                } while (k < cnt);
                            }
                            PhysicsActor** el = &GetActor(vec, j);
                            actor = (*el)->GetNxActor(iter);
                            iter = iter + 1;
                        }
                        ++j;
                    } while (j < (unsigned)vec->size());
                }
            } else {
                ShapeRef shape = self->physicsObject->FindShapeByName(&e->name);
                if (shape.ptr == 0)
                    return;
                if (e->type == 2) {
                    self->nxCloth->attachToShape(shape.ptr, e->arg);
                } else {
                    self->nxCloth->attachVertexToShape(e->f24, shape.ptr, *(NxVec3*)ToNxVec3FromVector4(vecA, e->vec), e->arg);
                }
                NxGroupsMask flags2 = shape.ptr->getGroupsMask();
                flags2.bits0 |= 0x800000;
                shape.ptr->setGroupsMask(flags2);
            }
            ++i;
        } while (i < count);
    }
}
