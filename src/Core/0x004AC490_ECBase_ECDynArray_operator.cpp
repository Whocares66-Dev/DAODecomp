namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> struct vector {
    int pad[4];
    void* operator=(void* other);
};
}

namespace ECBase {
struct ECString {
    int pad[7];
};

template<class T> class ECDynArray : public std::vector<std::wstring> {
public:
    void* operator=(void* other);
};
}

// FUNCTION: 0x004AC490
void* ECBase::ECDynArray<ECBase::ECString>::operator=(void* other)
{
    std::vector<std::wstring>::operator=(other);
    return this;
}
