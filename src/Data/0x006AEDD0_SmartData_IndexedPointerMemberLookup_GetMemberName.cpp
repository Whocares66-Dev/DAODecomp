namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class String {
public:
    void IntToWide(unsigned int value);
};

class CCreatureAttribute;

namespace ECBase {
template<class T> class ECDynArray;
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x006AEDD0
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute*> >::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((String*)&s_name)->IntToWide(index);
    return &s_name;
}
