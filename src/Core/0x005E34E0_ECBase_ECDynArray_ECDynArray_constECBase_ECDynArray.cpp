namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template <class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification>
class Attribute {
public:
    int unk0;
};
}

namespace std {
template <class T>
class vector {
public:
    void* operator=(void* other);
};
}

namespace GraphicsStructures {
template <class T>
class Array {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    Array() { first = 0; last = 0; end = 0; }
    ~Array();
};
}

namespace ECBase {
template <class T>
class ECDynArray : public GraphicsStructures::Array<T> {
public:
    ECDynArray(const ECDynArray& source);
};
}

// FUNCTION: 0x005E34E0
template <>
ECBase::ECDynArray<SmartData::Attribute<int> >::ECDynArray(const ECBase::ECDynArray<SmartData::Attribute<int> >& source)
{
    ((std::vector<SmartData::Attribute<int> >*)this)->operator=((void*)&source);
}
