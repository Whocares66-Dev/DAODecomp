namespace SmartData {
struct Attribute {
    int pad[4];
};
}

namespace std {
template<class T> struct vector {
    void* operator=(void* other);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* operator=(void* other);
};
}

// FUNCTION: 0x0062CDD0
void* ECBase::ECDynArray<SmartData::Attribute>::operator=(void* other)
{
    ((std::vector<SmartData::Attribute>*)this)->operator=(other);
    return this;
}
