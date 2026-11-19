// Candidate for 0x00764480 ArrayItemIteratorImpl::~ArrayItemIteratorImpl. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl() {}
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual void IsValid() = 0;
    virtual void Current() = 0;
    virtual void CurrentId() = 0;
    virtual void * Key(void* outRecord) = 0;
};

class ArrayItemIteratorImpl : public ItemIteratorImpl {
public:
    virtual ~ArrayItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual void IsValid();
    virtual void Current();
    virtual void CurrentId();
    void * Key(void* outRecord);
private:
    std::vector<void*> ArrayItemIteratorImpl_data;
    unsigned int index;
};

// FUNCTION: 0x00764480
ArrayItemIteratorImpl::~ArrayItemIteratorImpl() {}
