namespace std {
template<class T> class vector {
public:
    int pad0[4];
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace SmartData {
struct Attribute { int pad[7]; };
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
    void* operator=(const ECDynArray& other);
    static void Clear(void* unused, void* array);
};
}

// FUNCTION: 0x006F1B90
void ECBase::ECDynArray<SmartData::Attribute>::Clear(void* unused, void* array)
{
    ((ECDynArray<SmartData::Attribute>*)array)->operator=(ECDynArray<SmartData::Attribute>(0));
}
