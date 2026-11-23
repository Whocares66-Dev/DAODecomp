#pragma once
#include <ItemIteratorImpl.h>
#include <vector>
template<> std::vector<unsigned int>::vector(const std::vector<unsigned int>&);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
namespace ECBase {
template<class T> struct ECDynArray : std::vector<unsigned int> {
    ECDynArray(void* other) : std::vector<unsigned int>(*static_cast<std::vector<unsigned int>*>(other)) {}
    static T s_default;
    __forceinline unsigned int size() const { return _Myfirst == 0 ? 0 : static_cast<unsigned int>(_Mylast - _Myfirst); }
    __forceinline T& at(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return ((T*)_Myfirst)[i]; }
    __forceinline T& operator[](unsigned int i) { if (i < size()) return at(i); return s_default; }
};
}
class ArrayItemIteratorImpl : public ItemIteratorImpl {
public:
    ArrayItemIteratorImpl(void* itemArray);
    virtual ~ArrayItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual int IsValid();
    virtual CCItem* Current();
    virtual int CurrentId();
    virtual ItemLocation CurrentLocation();
protected:
    ECBase::ECDynArray<CCItem*> items;
    union { unsigned int index; int unk14; };
};

