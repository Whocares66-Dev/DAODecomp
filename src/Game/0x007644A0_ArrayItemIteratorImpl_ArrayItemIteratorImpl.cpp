namespace std {
template<class T>
struct vector {
    vector(void* other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int proxy;
    T* first;
    T* last;
    T* end;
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
    virtual void* CurrentLocation(void* outRecord) = 0;
};

class ArrayItemIteratorImpl : public ItemIteratorImpl {
public:
    ArrayItemIteratorImpl(void* itemArray);
    virtual ~ArrayItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual void IsValid();
    virtual void Current();
    virtual void CurrentId();
    virtual void* CurrentLocation(void* outRecord);
private:
    std::vector<unsigned int> ArrayItemIteratorImpl_data;
    unsigned int index;
};

// FUNCTION: 0x007644A0
ArrayItemIteratorImpl::ArrayItemIteratorImpl(void* itemArray) : ArrayItemIteratorImpl_data(itemArray)
{
    index = 0;
}
