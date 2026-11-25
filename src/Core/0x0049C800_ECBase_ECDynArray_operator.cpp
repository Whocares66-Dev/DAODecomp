namespace std {
template<class T> struct vector {
    void* operator=(void* other);
};
}

struct PRCItem {
    int pad[4];
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* operator=(void* other);
};
}

// FUNCTION: 0x0049C800
void* ECBase::ECDynArray<PRCItem>::operator=(void* other)
{
    ((std::vector<PRCItem>*)this)->operator=(other);
    return this;
}
