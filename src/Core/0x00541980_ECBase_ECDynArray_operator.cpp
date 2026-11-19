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

// FUNCTION: 0x00541980
void* ECBase::ECDynArray<unsigned char>::operator=(void* other)
{
    std::vector<unsigned char>::operator=(other);
    return this;
}
