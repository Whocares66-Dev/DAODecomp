namespace std {
template<class T> struct list {
    list(unsigned int n);
    list(const list& o);
    void push_back(T const& v);
    int pad[4];
};
template<class T> struct vector {
    vector(unsigned int n);
    ~vector();
    void push_back(const T& v);
    int pad0;
    T* first;
    T* last;
    int pad1;
};
template<class K, class V> struct map {
    map(V l);
    ~map();
    V& operator[](const K& k);
    int pad[9];
};
class wstring {
public:
    wstring();
    wstring(const wstring& source);
    ~wstring();
    int pad[7];
};
}

class InputWord {
public:
    unsigned int* StripModifiers(unsigned int* out) const;
    unsigned int word;
};

class InputMapper {
public:
    struct Entry;
    struct KeyWord;
    InputMapper();
    static void BuildKeyNames();
    static InputMapper* Get();
    unsigned int AddEntry(unsigned int* word, unsigned int* state, std::wstring* text, bool* flag);
    void* receiver;
    std::vector<Entry> texts;
    std::map<KeyWord, std::list<Entry*> > byKeyWithModifiers;
    std::map<KeyWord, std::list<Entry*> > byKeyWithoutModifiers;
    unsigned char remapping;
    unsigned char unk5C;
};

struct InputMapper::KeyWord {
    KeyWord(const unsigned int* first, const unsigned int* second);
    unsigned int word;
    unsigned int state;
};

struct InputMapper::Entry {
    Entry(unsigned int w, unsigned int s, std::wstring t, bool ignore);
    unsigned int word;
    unsigned int state;
    std::wstring text;
    bool ignoreModifiers;
};

// FUNCTION: 0x0087D480
unsigned int InputMapper::AddEntry(unsigned int* word, unsigned int* state, std::wstring* text, bool* flag)
{
    Entry* index;
    std::map<KeyWord, std::list<Entry*> >* m = &byKeyWithModifiers;
    KeyWord key(word, state);
    if (*flag) {
        key = KeyWord(((InputWord*)word)->StripModifiers((unsigned int*)&index), state);
        m = &byKeyWithoutModifiers;
    }
    std::vector<Entry>* v = &texts;
    unsigned int count;
    if (v->first == 0) {
        count = 0;
    } else {
        count = (unsigned int)(v->last - v->first);
    }
    index = (Entry*)count;
    v->push_back(Entry(key.word, key.state, *text, *flag));
    (*m)[key].push_back(index);
    return count;
}
