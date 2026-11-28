#pragma once
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma include_alias(                                                                                                 \
    "NxConvexForceFieldShapeDesc.h",                                                                                   \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Physics/include/NxConvexForceFieldShapeDesc.h")
#include <NxScene.h>
#include <NxActor.h>
#include <vector>
#include <string>
#include "ECBase/ECDynArray.h"
namespace Physics
{
class PhysicsActor;
class PhysicsCloth;
class ShapePrototype;
} // namespace Physics
namespace PhysicsObjectStorage
{
template <class T> class vector;
template <> class vector<Physics::ShapePrototype *>
{
  public:
    Physics::ShapePrototype **first;
    Physics::ShapePrototype **last;
    Physics::ShapePrototype **end;
    __forceinline unsigned size() const
    {
        if (first == 0)
            return 0;
        return last - first;
    }
    __forceinline Physics::ShapePrototype *&at(unsigned i) const
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline Physics::ShapePrototype *&operator[](unsigned i) const
    {
        if (i < size())
            return at(i);
        return ECBase::ECDynArray<Physics::ShapePrototype *>::s_default;
    }
};
} // namespace PhysicsObjectStorage
class Quaternion; // Quaternion.h (pointers only here)
namespace ECBase
{
class ECString;
} // namespace ECBase
#include "Graphics/IMemoryFootprint.h"
#include "Physics/IPhysicsObject.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/PhysicsActor.h"
namespace PhysicsObjectStorage
{
// the physics object's actor and cloth arrays: ECBase::ECDynArray, with the
// checked walks PhysicsObject.cpp's functions inline (the exe's code; a derived
// class reads the vector's protected words)
template <class T> class vector : public ECBase::ECDynArray<T>
{
  public:
    vector(unsigned);
    void push_back(const T &);
    bool empty() const;
    typedef std::_Vector_iterator<T, std::allocator<T> > iterator;
    __forceinline iterator begin()
    {
        return iterator(this->_Myfirst, this);
    }
    __forceinline iterator end()
    {
        return iterator(this->_Mylast, this);
    }
    __forceinline T &front()
    {
        return *begin();
    }
    __forceinline T &back()
    {
        return *(end() - 1);
    }
    __forceinline unsigned size() const
    {
        return this->_Myfirst == 0 ? 0 : this->_Mylast - this->_Myfirst;
    }
    __forceinline T &at(unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return *(this->_Myfirst + i);
    }
    __forceinline T &operator[](unsigned i)
    {
        if (i < size())
            return at(i);
        return ECBase::ECDynArray<T>::s_default;
    }
    __forceinline T *GetAt(unsigned i)
    {
        return i < size() ? &at(i) : &ECBase::ECDynArray<T>::s_default;
    }
    T *GetData()
    {
        return size() ? &front() : 0;
    }
    T *GetEnd()
    {
        return size() ? &back() + 1 : 0;
    }
    struct Iter
    {
        vector *owner;
        T *ptr;
        __forceinline Iter(vector *v, T *p) : owner(v), ptr(p)
        {
        }
        __forceinline Iter &operator-=(int n)
        {
            if (ptr - n > owner->_Mylast || ptr - n < owner->_Myfirst)
                _invalid_parameter_noinfo();
            ptr -= n;
            return *this;
        }
        __forceinline Iter operator-(int n) const
        {
            Iter t = *this;
            t -= n;
            return t;
        }
        __forceinline T &operator*()
        {
            if (ptr >= owner->_Mylast)
                _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    struct RangeIterator
    {
        vector *owner;
        T *ptr;
        __forceinline RangeIterator(T *p, vector *a) : owner(a), ptr(p)
        {
            if (!(a && a->_Myfirst <= p && p <= a->_Mylast))
                _invalid_parameter_noinfo();
        }
        __forceinline RangeIterator &operator+=(int n)
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr + n <= owner->_Mylast && ptr + n >= owner->_Myfirst))
                _invalid_parameter_noinfo();
            ptr += n;
            return *this;
        }
        __forceinline RangeIterator &operator-=(int n)
        {
            return *this += -n;
        }
        __forceinline RangeIterator operator-(int n) const
        {
            RangeIterator tmp = *this;
            return tmp -= n;
        }
        __forceinline T &operator*() const
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr < owner->_Mylast))
                _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    __forceinline T *firstPtr()
    {
        if (size())
            return &*RangeIterator(this->_Myfirst, this);
        return 0;
    }
    __forceinline T *endPtr()
    {
        return size() ? &*(RangeIterator(this->_Mylast, this) - 1) + 1 : 0;
    }
    __forceinline T *positionBegin()
    {
        T *p = this->_Myfirst;
        if (p != 0)
        {
            if (size() != 0)
            {
                if (p > this->_Mylast)
                    _invalid_parameter_noinfo();
                if (p >= this->_Mylast)
                    _invalid_parameter_noinfo();
                return p;
            }
        }
        return 0;
    }
    __forceinline T *positionEnd()
    {
        T *f = this->_Myfirst;
        if (f != 0)
        {
            T *l = this->_Mylast;
            if (size() != 0)
            {
                if (f > l)
                    _invalid_parameter_noinfo();
                struct
                {
                    T *volatile a;
                    T *volatile b;
                } sv;
                T *old = l;
                sv.b = old;
                if (old - 1 > this->_Mylast || old - 1 < this->_Myfirst)
                    _invalid_parameter_noinfo();
                T *p = l - 1;
                if (p >= this->_Mylast)
                    _invalid_parameter_noinfo();
                return p + 1;
            }
        }
        return 0;
    }
    T *orientationBegin()
    {
        T *f = this->_Myfirst;
        if ((f == 0 ? 0 : (int)(this->_Mylast - f)) != 0)
        {
            if (f > this->_Mylast)
                _invalid_parameter_noinfo();
            if (f >= this->_Mylast)
                _invalid_parameter_noinfo();
            return f;
        }
        return 0;
    }
    T *orientationEnd(T *volatile &saved)
    {
        T *f = this->_Myfirst;
        if ((f == 0 ? 0 : (int)(this->_Mylast - f)) != 0)
        {
            T *l = this->_Mylast;
            if (f > l)
                _invalid_parameter_noinfo();
            saved = l;
            if (l - 1 > this->_Mylast || l - 1 < this->_Myfirst)
                _invalid_parameter_noinfo();
            T *p = l - 1;
            if (p >= this->_Mylast)
                _invalid_parameter_noinfo();
            return p + 1;
        }
        return 0;
    }
};
} // namespace PhysicsObjectStorage

namespace Physics
{
class PhysicsScene;
}
namespace Physics
{
class PhysicsObject;
class PhysicsOwner
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void *FindActorBySimulatableNodeName(void *);
    virtual void vf1C();
    virtual unsigned vf20();
};
class PhysicsFound
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void *vf2();
};
struct ShapeRef;
class ClothDesc
{
  public:
    char pad0[0x68];
    int meshRef;
};
typedef PhysicsObjectStorage::vector<PhysicsActor *> PhysicsActorVec;
} // namespace Physics
namespace Physics
{
class PhysicsObject : public Physics::IPhysicsObject
{
  public:
    virtual ~PhysicsObject(); // slot 0, 0x0082B970
    virtual void GetMemoryFootprint(int *bytes,
                                    int *other); // override slot 1, matched, 0x00839220
    virtual void SetOwner(void *owner);          // slot 2, a folded setter of +0x28
                                                 // (Stub::SetDword_0x28 0x0054F750); name INFERRED
    virtual Physics::PhysicsActor *CreateActor(Physics::RigidBodyPrototype *desc, const ECBase::ECString &name,
                                               bool flag); // new slot 3, matched, 0x00839DA0
    virtual Physics::PhysicsActor *FindActorByLooseName(
        const ECBase::ECString &name);      // new slot 4, matched, 0x008398F0
    virtual void ReleaseActor(void *actor); // new slot 5, matched, 0x00839BD0
    virtual void RemoveActor(void *actor);  // new slot 6, matched, 0x00839C00
    virtual Physics::PhysicsCloth *CreateCloth(ClothDesc *desc, Physics::PhysicsCloth *arg2,
                                               void *meshData); // new slot 7, matched, 0x00839F10
    virtual /*?*/ void ReleaseCloth(
        /* signature not read: see the disassembly */); /* new slot 8, not yet
                                                           matched */
    virtual int HasActorsOrCloths();                    // new slot 9, matched, 0x00838FF0
    virtual void CreateJoints();                        // new slot 10, matched, 0x00839020
    virtual void CreateLinkedObjects();                 // new slot 11, matched, 0x00839560
    virtual void AttachCloths();                        // new slot 12, matched, 0x00839600
    virtual int GetColumnCount();                       // new slot 13, matched, 0x004ECF70
    virtual void SetUnk2C(int value);                   // slot 14, a folded setter of +0x2C (Stub::SetDword_0x2c
                                                        // 0x005552B0); name INFERRED
    virtual void SetPosition(float *pos);               // new slot 15, matched, 0x008393B0
    virtual void SetOrientation(Quaternion *q,
                                Quaternion *other);                       // new slot 16, matched, 0x00839470
    virtual void SetKinematic();                                          // new slot 17, matched, 0x008396A0
    virtual void SetDynamic();                                            // new slot 18, matched, 0x00839740
    virtual void AddGroupsMaskBits(unsigned int bits);                    // new slot 19, matched, 0x008397F0
    virtual int GetGroupsMask();                                          // new slot 20, matched, 0x00839080
    virtual unsigned int GetCombinedGroupsMask();                         // new slot 21, matched, 0x008390E0
    virtual void SetGroupsMask(unsigned int mask);                        // new slot 22, matched, 0x008398A0
    virtual void CreateTriggerShapes(float radius);                       // new slot 23, matched, 0x00839140
    virtual unsigned int GetActorNames(std::vector<std::wstring> *names); // new slot 24, matched, 0x00839FC0
    virtual void *FindActorByName(const ECBase::ECString &name);          // new slot 25, matched, 0x008392B0
    virtual void DisableCollisionsBetweenActors();                        // new slot 26, matched, 0x00839AE0
    virtual void SetRoomId(int roomId);                                   // new slot 27, matched, 0x00839340
    virtual void *FindActorBySimulatableNodeName(void *arg);              // new slot 28, matched, 0x0082B950
    PhysicsObject(PhysicsScene *scene, void *owner);
    ShapeRef FindShapeByName(void *name);
    PhysicsObjectStorage::vector<PhysicsActor *> actors;
    PhysicsObjectStorage::vector<PhysicsCloth *> cloths;
    PhysicsOwner *owner;
    int unk2C;
};
} // namespace Physics
