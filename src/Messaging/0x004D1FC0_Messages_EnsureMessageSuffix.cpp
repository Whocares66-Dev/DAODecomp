namespace std {
class wstring {
public:
    int allocator;
    union { wchar_t buffer[8]; wchar_t* ptr; } storage;
    unsigned size;
    unsigned capacity;
    wstring() {}
    wstring(const wstring& other);
    ~wstring();
    void* append(const wchar_t* s);
    bool FUN_004C0E80(const wchar_t* s);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    std::wstring Right(int n);
};
}

namespace Messages {

// FUNCTION: 0x004D1FC0
std::wstring EnsureMessageSuffix(const std::wstring& name)
{

    std::wstring result = name;
    if (((ECBase::ECString*)&result)->Right(7).FUN_004C0E80(L"Message")) {
        result.append(L"Message");
    }
    return result;
}

}

