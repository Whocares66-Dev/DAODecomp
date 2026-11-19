namespace SmartData {
struct Attribute {
    char pad[0x10];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    bool operator==(ECDynArray* other);
};
}

namespace std {
template<class T> bool operator==(const ECBase::ECDynArray<T>& a, const ECBase::ECDynArray<T>& b);
}

// FUNCTION: 0x006F0FE0
bool ECBase::ECDynArray<SmartData::Attribute>::operator==(ECDynArray* other)
{
    return std::operator==(*this, *other);
}
