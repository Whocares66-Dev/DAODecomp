// Isolate the header namespace from the legacy mapper class declaration.
#define InputMapper InputMapperDeclarations
#include "InputMapper/KeyWord.h"
#include "InputMapper/Entry.h"
#undef InputMapper
// These legacy headers independently declare their standard-library helpers.
#define wstring InputWordWString
#define vector InputWordVector
#include "InputWord.h"
#undef vector
#undef wstring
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
}

class Core {
public:
    int pad0[2];
    int unk8;
    template<class T> void ListRemoveValue(T* value);
};

class InputMapper {
public:
    typedef InputMapperDeclarations::KeyWord KeyWord;
    typedef InputMapperDeclarations::Entry Entry;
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
    KeyWord kw = MergeEvent(key.value, (int)e.state);
    if (e.ignoreModifiers) {
        unsigned int stripped;
        kw = MergeEvent(*key.StripModifiers(&stripped), (int)e.state);
        m = &byKeyWithoutModifiers;
    }
    if (kw != &e.word) {
        ((Core&)(*m)[*(KeyWord*)&e]).ListRemoveValue(&index);
        e.word = kw.word;
        e.state = kw.state;
        (*m)[*(KeyWord*)&e].push_back(index);
    }
}
