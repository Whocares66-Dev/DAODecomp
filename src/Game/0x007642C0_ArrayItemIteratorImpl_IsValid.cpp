namespace std {
template<class T>
struct vector {
    unsigned int size() const { if (first == 0) return 0; return (unsigned int)(last - first); }
    int proxy;
    T* first;
    T* last;
    T* end;
};
}

class ArrayItemIteratorImpl {
public:
    virtual ~ArrayItemIteratorImpl();
    bool IsValid();
private:
    std::vector<void*> items;
    unsigned int index;
};

// FUNCTION: 0x007642C0
bool ArrayItemIteratorImpl::IsValid()
{
    return index < items.size();
}
