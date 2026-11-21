extern "C" void __cdecl _invalid_parameter_noinfo();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
template<class T> struct list {
    void push_back(const unsigned int& value);
    int pad[4];
};
template<class K, class V> struct map {
    V& operator[](const K& key);
    int pad[9];
};
template<class T> struct vector {
    int proxy;
    T* first;
    T* last;
    T* cap;
    __forceinline unsigned int size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& at(const unsigned& j) {
        if (first) {
            unsigned i = j;
            if (i < size()) return checked(i);
        }
        return s_default;
    }
    static T s_default;
};
struct wstring {
    wstring();
    wstring(const wstring& source);
    ~wstring();
    int pad[7];
};
}

class Core {
public:
    int pad0[2];
    int unk8;
    template<class T> void ListRemoveValue(T* value);
};

class InputWord {
public:
    unsigned int* StripModifiers(unsigned int* out) const;
    unsigned int value;
};

class InputMapper {
public:
    struct KeyWord {
        KeyWord(const unsigned int* first, const unsigned int* second);
        unsigned int word;
        int state;
        bool operator!=(const KeyWord& other);
    };
    struct Entry : KeyWord {
        std::wstring text;
        bool ignoreModifiers;
    };
    static KeyWord __cdecl MergeEvent(const unsigned int& word, const unsigned int& state);
    void SetMappingValue(unsigned int index, const InputWord& key);
    void* receiver;
    std::vector<Entry> texts;
    std::map<KeyWord, std::list<Entry*> > byKeyWithModifiers;
    std::map<KeyWord, std::list<Entry*> > byKeyWithoutModifiers;
};

// FUNCTION: 0x0087D5A0
void InputMapper::SetMappingValue(unsigned int index, const InputWord& key)
{
    _ReadWriteBarrier(); 
    Entry& e = texts.at(index);
    std::map<KeyWord, std::list<Entry*> >* m = &byKeyWithModifiers;
    KeyWord kw = MergeEvent(key.value, e.state);
    if (e.ignoreModifiers) {
        unsigned int stripped;
        kw = MergeEvent(*key.StripModifiers(&stripped), e.state);
        m = &byKeyWithoutModifiers;
    }
    if (kw != e) {
        ((Core&)(*m)[e]).ListRemoveValue(&index);
        e.word = kw.word;
        e.state = kw.state;
        (*m)[e].push_back(index);
    }
}
