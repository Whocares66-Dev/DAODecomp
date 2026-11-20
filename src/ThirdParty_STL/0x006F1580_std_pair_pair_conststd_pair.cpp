namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
}

namespace ECBase {
struct ECString {
    int pad[7];
    ~ECString();
};

template<class T> struct ECDynArray {
    int pad[2];
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
};

}

namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const pair& other);
    ~pair();
};
}

// FUNCTION: 0x006F1580
std::pair<std::wstring, ECBase::ECDynArray<ECBase::ECString> >::pair(const std::pair<std::wstring, ECBase::ECDynArray<ECBase::ECString> >& other)
    : first(other.first), second(other.second)
{
}
