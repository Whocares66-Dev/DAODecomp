namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
};
}

namespace std {
template <class T>
class vector {
public:
    void _Tidy();
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray(unsigned int count);
    void* operator=(const ECDynArray& other);
    ~ECDynArray() { ((std::vector<T>*)this)->_Tidy(); }
    int pad[4];
};
}

namespace SmartData {
template <class T>
void ArrayFromText(void* text, void* dst);
}

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;

// FUNCTION: 0x005E4B20
template <>
void SmartData::ArrayFromText<ECBase::ECDynArray<AttrInt>>(void* text, void* dst)
{
    ((ECBase::ECDynArray<AttrInt>*)dst)->operator=(ECBase::ECDynArray<AttrInt>(0));
}
