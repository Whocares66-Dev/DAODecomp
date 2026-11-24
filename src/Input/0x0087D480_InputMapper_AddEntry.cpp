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
    unsigned int AddEntry(unsigned int* word, unsigned int* state, ECBase::ECString* text, bool* flag);
    void* receiver;
    ECBase::ECDynArray<Entry> texts;
    std::map<KeyWord, std::list<Entry*> > byKeyWithModifiers;
    std::map<KeyWord, std::list<Entry*> > byKeyWithoutModifiers;
    unsigned char remapping;
    unsigned char unk5C;
};

struct InputMapper::Entry {
    Entry(unsigned int w, unsigned int s, ECBase::ECString t, bool ignore);
    unsigned int word;
    unsigned int state;
    ECBase::ECString text;
    bool ignoreModifiers;
};

// the exe has the entry vector's push_back out of line
template<> void std::vector<InputMapper::Entry>::push_back(const InputMapper::Entry& v);

// FUNCTION: 0x0087D480
unsigned int InputMapper::AddEntry(unsigned int* word, unsigned int* state, ECBase::ECString* text, bool* flag)
{
    Entry* index;
    std::map<KeyWord, std::list<Entry*> >* m = &byKeyWithModifiers;
    KeyWord key(word, state);
    if (*flag) {
        key = KeyWord(((InputWord*)word)->StripModifiers((unsigned int*)&index), state);
        m = &byKeyWithoutModifiers;
    }
    unsigned int count = texts.size();
    index = (Entry*)count;
    texts.push_back(Entry(key.word, key.state, *text, *flag));
    (*m)[key].push_back(index);
    return count;
}
