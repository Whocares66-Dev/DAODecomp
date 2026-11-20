namespace std {
struct wstring {
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

class VectorUA4f {
public:
    VectorUA4f(const VectorUA4f& other);
    void Release();
};

class StringHandlePair {
public:
    std::wstring text;
    VectorUA4f res;
    StringHandlePair(const std::wstring& name, const void* handle);
    ~StringHandlePair();
};

// FUNCTION: 0x00542AB0
StringHandlePair::StringHandlePair(const std::wstring& name, const void* handle)
    : text(name), res(*(const VectorUA4f*)handle)
{
}
