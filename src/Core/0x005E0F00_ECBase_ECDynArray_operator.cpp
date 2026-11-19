namespace std {
template<class T> struct vector {
    void* operator=(void* other);
};
}

namespace SmartData {
struct Attribute;
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void* operator=(void* other);
};
}

// FUNCTION: 0x005E0F00
void* ECBase::ECDynArray<SmartData::Attribute>::operator=(void* other)
{
    std::vector<SmartData::Attribute>::operator=(other);
    return this;
}
