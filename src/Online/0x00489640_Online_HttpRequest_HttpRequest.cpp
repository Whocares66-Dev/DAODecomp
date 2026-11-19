namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& o);
    ~wstring();
    int pad[7];
};
}

namespace Online {
class NameValueMap {
public:
    NameValueMap(std::wstring s);
    ~NameValueMap();
    int pad0[0x60 / 4];
};

class HttpRequest {
public:
    HttpRequest(unsigned type, bool withDefaults);
    void AddDefaultParameters();
    unsigned char enabled;
    unsigned type;
    NameValueMap map1;
    NameValueMap map2;
};
}

// FUNCTION: 0x00489640
Online::HttpRequest::HttpRequest(unsigned type, bool withDefaults)
    : enabled(1), type(type), map1(std::wstring()), map2(std::wstring())
{
    if (withDefaults)
        AddDefaultParameters();
}
