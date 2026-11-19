namespace std {
struct _String_base {
};
struct _String_val : _String_base {
    int _Alval;
};
struct wstring : _String_val {
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& append(const wchar_t* s);
    bool empty() const { return _Mysize == 0; }
    union {
        wchar_t _Buf[8];
        wchar_t* _Ptr;
    } _Bx;
    unsigned int _Mysize;
    unsigned int _Myres;
};
}

class RIMTree {
public:
    static std::wstring MakeRimFileName(const std::wstring& name);
};

// FUNCTION: 0x00A58510
std::wstring RIMTree::MakeRimFileName(const std::wstring& name) {
    std::wstring result(name);
    if (!result.empty()) {
        result.append(L".rim");
    }
    return result;
}


