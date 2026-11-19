namespace std {
class wstring {
public:
    int pad0;
    wchar_t* ptr;
    int pad1[4];
    unsigned int capacity;
    wstring();
    wstring(const wstring& source);
    ~wstring();
};

template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unk1;
    void push_back(T* v);
    void InsertVectorElementAt(T* val, unsigned int index);
    int size() const { return first == 0 ? 0 : (int)(last - first); }
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Left(int n);
};
}

struct TagIndexEntry {
    wchar_t name[66];
    int value;
};

class CCModule {
public:
    char pad0[0x198];
    std::vector<TagIndexEntry> tagIndex;
    unsigned int FindTagIndex(const wchar_t* tag);
    int SetNamedSlot(ECBase::ECString* a, int b);
};

// FUNCTION: 0x00602650
int CCModule::SetNamedSlot(ECBase::ECString* a, int b)
{
    std::wstring s = a->Left(0x40);
    const wchar_t* tag = s.ptr;
    if (s.capacity < 8) {
        tag = (const wchar_t*)&s.ptr;
    }
    unsigned int index = FindTagIndex(tag);
    TagIndexEntry e;
    e.value = b;
    const wchar_t* p = s.ptr;
    if (s.capacity < 8) {
        p = (const wchar_t*)&s.ptr;
    }
    wchar_t* d = e.name;
    wchar_t c;
    do {
        c = *p;
        *d = c;
        ++p;
        ++d;
    } while (c != 0);
    if ((int)index < tagIndex.size()) {
        tagIndex.InsertVectorElementAt(&e, index);
    } else {
        tagIndex.push_back(&e);
    }
    return 1;
}
