namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class A, class B, class C> class Attribute {
public:
    int pad[1];
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* operator=(const std::vector<T>& other);
};
}

typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> FloatAttr;

// FUNCTION: 0x007B7960
void __cdecl ClearByAssign(void* vector, void* unused)
{
    ((ECBase::ECDynArray<FloatAttr>*)unused)->operator=(std::vector<FloatAttr>(0));
}
