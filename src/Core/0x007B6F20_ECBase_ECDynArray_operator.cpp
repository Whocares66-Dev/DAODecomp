namespace std {
template<class T> struct vector {
    void* operator=(void* other);
};
}

namespace SmartData {
struct Attribute {
    int pad[1];
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void* operator=(void* other);
};
}

// FUNCTION: 0x007B6F20
void* ECBase::ECDynArray<SmartData::Attribute>::operator=(void* other)
{
    std::vector<SmartData::Attribute>::operator=(other);
    return this;
}
