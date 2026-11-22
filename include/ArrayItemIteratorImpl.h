#pragma once
#include <ItemIteratorImpl.h>
inline ItemIteratorImpl::~ItemIteratorImpl() {}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace SmartData { class Attribute { public: int pad0[3]; int unkC; int Get(); }; }
class CCItem { public: int unk0; SmartData::Attribute field_0x4; };
namespace std {
template<class T> struct vector {
    vector(void* other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int proxy; T* first; T* last; T* end;
};
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<unsigned int> {
    ECDynArray(void* other) : std::vector<unsigned int>(other) {}
    static T s_default;
    __forceinline unsigned int size() const { return first == 0 ? 0 : static_cast<unsigned int>(last - first); }
    __forceinline T& at(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return ((T*)first)[i]; }
    __forceinline T& operator[](unsigned int i) { if (i < size()) return at(i); return s_default; }
};
}
class ArrayItemIteratorImpl : public ItemIteratorImpl {
public:
    ArrayItemIteratorImpl(void* itemArray);
    virtual ~ArrayItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual bool IsValid();
    virtual CCItem* Current();
    virtual int CurrentId();
    virtual ItemLocation CurrentLocation();
private:
    ECBase::ECDynArray<CCItem*> items;
    union { unsigned int index; int unk14; };
};

