namespace std {
class wstring {
public:
    wstring();
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
    wstring substr(unsigned pos, unsigned count) const;
    const wchar_t* c_str() const { const wchar_t* p = storage.ptr; if (capacity < 8) p = storage.buf; return p; }
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } storage;
    unsigned size;
    unsigned capacity;
};
}

namespace DirtySDK {
int ProtoHttpStatus(int proto, int code, char* buf, int size);
}

namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, int pos);
};
}

class String {
public:
    long WideToLongSigned();
};

class HttpManager {
public:
    int proto;  // +0x00
    int GetResponseStatusCode();
};

// FUNCTION: 0x0048F7C0
int HttpManager::GetResponseStatusCode()
{
    char buf[1024];
    int result = 0;
    if (DirtySDK::ProtoHttpStatus(proto, 0x68747874, buf, 0x400) >= 0) {
        std::wstring text(buf);
        std::wstring space;
        std::wstring unused;
        {
            std::wstring sep(" ");
            space = sep;
        }
        int idx = ((ECBase::ECString*)&text)->Find(space.c_str(), 0);
        if (idx >= 0) {
            std::wstring sub;
            sub = text.substr(space.size + idx, (unsigned)-1);
            result = ((String*)&sub)->WideToLongSigned();
        }
    }
    return result;
}

