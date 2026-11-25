#pragma once
#define DAO_SMARTDATA_ATTRIBUTE_REAL  // CGameObject.h: the legacy Attribute steps aside
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/IndexedMemberLookup.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "SmartData/ExplicitObjectIDMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/CustomStorage.h"
#include "SmartData/ObserverNotification.h"
namespace ECBase { template<class T> class ECDynArray; }
namespace SmartData {
#define DAO_SMARTDATA_ATTRIBUTE_SLOTS \
    virtual void* FindMember(unsigned int); \
    virtual ~Attribute(); \
    virtual int HasMember(unsigned int); \
    virtual void AddMember(unsigned int, void*); \
    virtual void RemoveMember(unsigned int); \
    virtual unsigned char SetMemberName(void*, unsigned int); \
    virtual unsigned int GetMemberId(void*); \
    virtual void* GetMemberName(unsigned int); \
    virtual void vf20(); \
    virtual void NotifyObservers(); \
    virtual void SetFromText(void*); \
    virtual void* GetTextInto(void*); \
    virtual void* GetText(void*); \
    virtual double GetNumber(); \
    virtual int* GetTypeTag(); \
    virtual bool SetFromAttribute(void*); \
    virtual int GetMemberCount(); \
    virtual void* CreateMemberIterator(); \
    virtual void vf48(); \
    virtual void* GetOwner(); \
    virtual void RefreshData(); \
    virtual Attribute* Set(T);
template<class T, template<class> class L = NoMemberLookup, template<class> class S = InternalStorage, class N = ObserverNotification>
class Attribute : public IAttribute, public L<T>, public S<T>, public N {
public:
    Attribute(const T&) throw();
    Attribute(const Attribute&) throw();
    T Get();
    T& GetRef() { return this->value; }
    // out of line in the exe: callers copy the value from the address it returns (0x006B156D, folded at
    // 0x00403C70, which returns this+0xC)
    T* GetValueAddress();
    DAO_SMARTDATA_ATTRIBUTE_SLOTS
};
// Arrays: the constructors can throw (the array's copy allocates), so callers keep the unwinding state around the call;
// scalar and pointer values (the primary template) construct without it.
template<class E, template<class> class L, template<class> class S, class N>
class Attribute<ECBase::ECDynArray<E>, L, S, N> : public IAttribute, public L<ECBase::ECDynArray<E> >, public S<ECBase::ECDynArray<E> >, public N {
public:
    typedef ECBase::ECDynArray<E> T;
    Attribute(const T&);
    Attribute(const Attribute&);
    T Get();
    T& GetRef() { return this->value; }
    T* GetValueAddress();
    DAO_SMARTDATA_ATTRIBUTE_SLOTS
};
template<template<class> class L, template<class> class S, class N>
class Attribute<ECBase::ECString, L, S, N> : public IAttribute, public L<ECBase::ECString>, public S<ECBase::ECString>, public N {
public:
    Attribute(const ECBase::ECString&);
    ECBase::ECString& GetRef() { return this->value; }
    ECBase::ECString* GetValueAddress();
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual unsigned int GetMemberId(void*);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void Set(const ECBase::ECString&);
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > >, public InternalStorage<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > >, public ObserverNotification {
public:
    // VC8 explicit overrides select the base implementations of pure slots.
    virtual int IAttribute::HasMember(unsigned int);
    virtual unsigned int IAttribute::GetMemberId(void*);
    virtual void IAttribute::NotifyObservers();
    virtual int* IAttribute::GetTypeTag();
    virtual bool IAttribute::SetFromAttribute(void*);
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* Set(void*);
    void AddNamedMember(const ECBase::ECString& name, IAttribute* member) {
        unsigned int id = Crc32Wide(name.c_str(), name.size());
        AddMember(id, member);
        SetMemberName((void*)&name, id);
    }
};
}
