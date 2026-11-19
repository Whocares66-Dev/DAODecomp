namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
};
}

namespace std {
class wstring : public ECBase::ECString {
public:
    wchar_t pad[14];
    ~wstring();
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

struct AddInRecord {
    int pad[7];
    bool UidEqualsNoCase(void* other);
};

// FUNCTION: 0x005ECA90
bool AddInRecord::UidEqualsNoCase(void* other) {
    return ((String*)((char*)this + 0x1c))->ToLowerAscii().operator==(((String*)((char*)other + 0x1c))->ToLowerAscii());
}
