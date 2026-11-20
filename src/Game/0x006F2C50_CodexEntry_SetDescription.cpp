namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

struct TlkString {
    unsigned char strRef;
    int flags;
    std::wstring text;
    unsigned char b24;
    unsigned char b25;
    unsigned char b26;
};

namespace SmartData {
struct NoMemberLookup;
struct IndexedMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T, class L, class S, class O>
class Attribute {
public:
    T* GetAddress_0xC();
    int pad[0x34 / 4];
};
}

typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> TlkAttr;

namespace ECBase {
template<class T> class ECDynArray {
public:
    void resize(unsigned int count);
    unsigned int size() const { T* b = *(T* const volatile*)&begin; return b == 0 ? 0 : (unsigned int)(end - b); }
    T& operator[](unsigned int i) {
        if (IsValidIndex(i))
            return begin[i];
        return s_default;
    }
    bool IsValidIndex(unsigned int i) const {
        return i < size();
    }
    static T s_default;
    int unk0;
    T* begin;
    T* end;
};
}

struct BoolAttr {
    bool* GetAddress_0xC();
    int pad[4];
};
struct ArrAttr {
    ECBase::ECDynArray<TlkAttr>* GetAddress_0xC();
    int pad[7];
};

class CodexEntry {
public:
    void SetDescription(unsigned int index, const TlkString& text, bool markUpdated);
    char pad0[0xc4];
    BoolAttr locked;
    BoolAttr updated;
    ArrAttr descriptions;
};

// FUNCTION: 0x006F2C50
void CodexEntry::SetDescription(unsigned int index, const TlkString& text, bool markUpdated)
{
    ECBase::ECDynArray<TlkAttr>* arr = descriptions.GetAddress_0xC();
    if (arr->size() <= index)
        arr->resize(index + 1);
    *(*arr)[index].GetAddress_0xC() = text;
    *locked.GetAddress_0xC() = false;
    if (markUpdated)
        *updated.GetAddress_0xC() = true;
}
