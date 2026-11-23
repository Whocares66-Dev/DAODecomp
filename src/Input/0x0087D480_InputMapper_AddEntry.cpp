#include "InputWordLegacyTypes.h"
#include "InputWord.h"  // verified class header (tools/adopt.py)
// Isolate the shared key namespace from the legacy mapper class declaration.
#define InputMapper InputMapperDeclarations
#include "InputMapper/KeyWord.h"
#undef InputMapper
namespace std {
template<class T> struct list {
    list(unsigned int n);
    list(const list& o);
    void push_back(T const& v);
    int pad[4];
};
template<class K, class V> struct map {
    map(V l);
    ~map();
    V& operator[](const K& k);
    int pad[9];
};
}

class InputMapper {
public:
    struct Entry;
    typedef InputMapperDeclarations::KeyWord KeyWord;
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

struct InputMapper::Entry {
    Entry(unsigned int w, unsigned int s, std::wstring t, bool ignore);
    unsigned int word;
    unsigned int state;
    std::wstring text;
    bool ignoreModifiers;
};

// Reuse the shared vector layout for the legacy append interface.
// This view adds no storage and is used only to declare the external call.
namespace std {
template<> class vector<InputMapper::Entry*> : public vector<InputMapper::Entry> {
public:
    void push_back(const InputMapper::Entry& v);
};
}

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
    static_cast<std::vector<Entry*>*>(v)->push_back(Entry(key.word, key.state, *text, *flag));
    (*m)[key].push_back(index);
    return count;
}
