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
    void* Set(void* value);
};

template <class T>
void ArrayFromText(void* text, void* dst);
}

namespace ECBase {
class ECString {
public:
    bool operator!=(const ECString& other);
};
}

namespace std {
template <class T>
class vector {
public:
    ~vector();
    int pad[4];
};
}

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
    void* operator=(const ECDynArray& other);
};
}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x005E3C10
template <>
void SmartData::ArrayFromText<ECBase::ECDynArray<AttrT> >(void* text, void* dst)
{
    ((ECBase::ECDynArray<AttrT>*)dst)->operator=(ECBase::ECDynArray<AttrT>(0));
}
