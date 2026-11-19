namespace SmartData {
struct Attribute {
    int pad[2];
};
}

namespace std {
template<class T> class vector {
public:
    void* operator=(void* other);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void* operator=(void* other);
};
}

// FUNCTION: 0x006B1090
void* ECBase::ECDynArray<SmartData::Attribute>::operator=(void* other)
{
    std::vector<SmartData::Attribute>::operator=(other);
    return this;
}
