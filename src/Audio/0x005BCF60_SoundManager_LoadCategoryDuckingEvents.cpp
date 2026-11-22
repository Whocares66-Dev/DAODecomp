extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}
namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } bx;
    unsigned size;
    int capacity;
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
    unsigned find(const wstring& s, unsigned pos) const;
    wstring substr(unsigned pos, unsigned n);
};

}

namespace ECBase {
class ECString : public std::wstring {};
}

namespace std {
template<class T>
class vector {
public:
    int pad;
    T* first;
    T* last;
    T* end;
    vector(unsigned count);
    ~vector();
    __forceinline T& checked(unsigned i) {
        T* begin = first;
        if (begin && i < size()) {
            return begin[i];
        }
        _ReadWriteBarrier();
        return ECBase::ECDynArray<ECBase::ECString>::s_default;
    }
    unsigned size() { return first == 0 ? 0 : static_cast<unsigned>(last - first); }
    T& operator[](unsigned i) { return first && i < size() ? first[i] : ECBase::ECDynArray<ECBase::ECString>::s_default; }
};
}

class SoundEventInstance {
public:
    char pad0[200];
    SoundEventInstance();
    ~SoundEventInstance();
    void CreateContent();
    bool Resolve(const std::wstring& name, bool loadProject, bool precache, int mode);
};

struct DuckEntry {
    SoundEventInstance* inst;
    int count;
    DuckEntry() : inst(0), count(0) {}
};

namespace std {
template<class K, class V>
class map {
public:
    void insert(const K& key, V const& value);
};
}

class SoundManager {
public:
    char pad0[0xF4];
    std::map<std::wstring, DuckEntry*> categoryDuckingEvents;

    bool GetProjectEventNames(const std::wstring& project, std::vector<std::wstring>* names);
    void LoadCategoryDuckingEvents();
};

// FUNCTION: 0x005BCF60
void SoundManager::LoadCategoryDuckingEvents()
{
    std::vector<std::wstring> categories(0);
    GetProjectEventNames(std::wstring(L"audio_categories"), &categories);
    unsigned count = categories.size();
    for (unsigned i = 0; i < count; ++i) {
        std::wstring name(categories[i]);
        std::wstring prefix(L"/CategoryDucking/");
        int pos = name.find(prefix, 0);
        if (pos > 0) {
            unsigned prefixLength = prefix.size;
            std::wstring& source = categories.checked(i);
            std::wstring sub = source.substr(prefixLength + pos, 0xffffffff);
            DuckEntry* entry = new DuckEntry();
            DuckEntry* const value = entry;
            SoundEventInstance* inst = new SoundEventInstance();
            entry->inst = inst;
            inst->CreateContent();
            if (entry->inst->Resolve(name, false, false, 0)) {
                categoryDuckingEvents.insert(sub, value);
            } else {
                delete entry->inst;
                delete entry;
            }
        }
    }
}
