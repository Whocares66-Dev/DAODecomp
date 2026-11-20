namespace std {
template<class T> struct vector {
    void* operator=(void* other);
};
}

namespace ECBase {
struct PrereqItem {
    int pad[4];
};

template<class T> class ECDynArray : public std::vector<T> {
public:
    void* operator=(void* other);
};
}

// FUNCTION: 0x00872780
void* ECBase::ECDynArray<ECBase::PrereqItem>::operator=(void* other)
{
    std::vector<ECBase::PrereqItem>::operator=(other);
    return this;
}
