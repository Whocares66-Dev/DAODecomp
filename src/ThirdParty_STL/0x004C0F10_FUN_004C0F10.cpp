namespace std {
class wstring {
    int unk0;
    union {
        wchar_t* heap;
        wchar_t local[8];
    } storage;
    unsigned length;
    unsigned capacity;

public:
    __forceinline unsigned size() const { return length; }
    __forceinline const wchar_t* c_str() const {
        return capacity >= 8 ? storage.heap : storage.local;
    }
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool FUN_004C0F10(const ECString& suffix, unsigned count) const;
};
}

bool WideEqualNoCase(const wchar_t*, const wchar_t*, unsigned);

// Compares up to count trailing characters, ignoring case.
// FUNCTION: 0x004C0F10
bool ECBase::ECString::FUN_004C0F10(const ECString& suffix, unsigned count) const
{
    const unsigned thisLength = size();
    if (thisLength < count) {
        if (thisLength == suffix.size())
            count = thisLength;
        else
            return false;
    } else if (suffix.size() < count) {
        return false;
    }

    return WideEqualNoCase(c_str() + (size() - count),
                           suffix.c_str() + (suffix.size() - count), count);
}

