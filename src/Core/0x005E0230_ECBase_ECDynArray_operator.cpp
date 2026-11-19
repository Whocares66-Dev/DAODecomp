namespace SmartData {
struct Attribute {
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    bool operator==(void* other);
    int operator!=(void* other);
};
}

// FUNCTION: 0x005E0230
int ECBase::ECDynArray<SmartData::Attribute>::operator!=(void* other)
{
    bool eq = operator==(other);
    return !eq;
}
