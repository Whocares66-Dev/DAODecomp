class CCItem;
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T>
struct ECDynArray {
    int proxy;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned int size() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }

    __forceinline T& at(unsigned int i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& operator[](unsigned int i) {
        if (i < size())
            return at(i);
        return s_default;
    }
};
}

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl();
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual bool IsValid() = 0;
    virtual CCItem* Current() = 0;
};

class ArrayItemIteratorImpl : public ItemIteratorImpl {
public:
    virtual CCItem* Current();
private:
    ECBase::ECDynArray<CCItem*> items;
    unsigned int index;
};

// FUNCTION: 0x00764250
CCItem* ArrayItemIteratorImpl::Current()
{
    return items[index];
}
