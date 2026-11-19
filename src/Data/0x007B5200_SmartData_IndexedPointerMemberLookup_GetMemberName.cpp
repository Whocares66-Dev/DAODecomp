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
    void IntToWide(int value);
};

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, int index);
};
}

// FUNCTION: 0x007B5200
void* SmartData::IndexedPointerMemberLookup::GetMemberName(void* array, int index)
{
    static std::wstring s_name;
    ((String*)&s_name)->IntToWide(index);
    return &s_name;
}
