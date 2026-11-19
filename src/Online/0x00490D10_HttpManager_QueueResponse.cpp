namespace std {
template<class T> struct vector {
    int pad[3];
    void push_back(const T& v);
};
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    void operator=(const wstring& s);
};
}

namespace ECBase {
class ECString {
public:
    char data[0x1c];
    ECString(const char* s, unsigned int n) { Assign(s, n); }
    ~ECString();
    void Assign(const char* s, unsigned int n);
};
}

struct OnlineRec24 {
    int a;
    int b;
};

class HttpManager {
public:
    char pad0[0x48];
    int field48;
    char pad4c[0x18];
    std::vector<OnlineRec24> records;  // +0x64
    int GetResponseStatusCode();
    void QueueResponse(void* body, int length);
};

// FUNCTION: 0x00490D10
void HttpManager::QueueResponse(void* body, int length)
{
    ECBase::ECString text((const char*)body, length);
    std::wstring tmp;
    OnlineRec24 rec;
    rec.a = field48;
    tmp = *(std::wstring*)&text;
    rec.b = GetResponseStatusCode();
    records.push_back(rec);
}
