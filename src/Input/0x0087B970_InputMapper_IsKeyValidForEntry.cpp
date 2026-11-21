extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int proxy;
    T* first;
    T* last;
    T* cap;
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& at(const unsigned& j) {
        if (first) {
            unsigned i = j;
            if (i < size()) return checked(i);
        }
        return s_default;
    }
    __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    static T s_default;
};
}
class InputMapper {
public:
    struct KeyWord {
        unsigned word;
        unsigned state;
        KeyWord() : word(0), state(0) {}
        bool operator!=(const KeyWord& other);
    };
    struct Entry { unsigned word; unsigned state; int pad[8]; };
    static KeyWord __cdecl MergeEvent(const unsigned& word, const unsigned& state);
    int IsKeyValidForEntry(unsigned index, unsigned* key);
    void* receiver;
    std::vector<Entry> texts;
};
// FUNCTION: 0x0087B970
int InputMapper::IsKeyValidForEntry(unsigned index, unsigned* key) {
    Entry& entry = texts.at(index);
    if (*key != 0) {
        unsigned state = entry.state;
        KeyWord zero;
        if (!(zero != MergeEvent(*key, state))) return 0;
    }
    return 1;
}
