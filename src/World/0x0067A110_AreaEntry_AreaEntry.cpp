namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class AreaEntry {
public:
    char pad0[0x18];
    std::wstring name;
    std::wstring path;
    AreaEntry();
    ~AreaEntry();
};

// FUNCTION: 0x0067A110
AreaEntry::~AreaEntry()
{
}
