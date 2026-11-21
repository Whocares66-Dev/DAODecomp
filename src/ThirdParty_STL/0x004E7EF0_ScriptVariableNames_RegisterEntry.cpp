#include <memory>

class ScriptVariableNames;
namespace std {
template<class T> struct vector;
template<class T> struct _Vector_iterator {
    const vector<T>* _Mycont;
    T* _Myptr;
    _Vector_iterator(T* ptr, const vector<T>* owner) {
        if (!(owner && owner->first <= ptr && ptr <= owner->last)) _invalid_parameter_noinfo();
        _Mycont = owner;
        _Myptr = ptr;
    }
};
template<class T> struct vector {
    int unk0; T* first; T* last; T* end;
    static T s_default;
    typedef _Vector_iterator<T> iterator;
    iterator insert(iterator, const T&);
    unsigned size() const { if (first == 0) return 0; return last-first; }
    unsigned capacity() const { return first ? end-first : 0; }
    __forceinline T* _Ufill(T* ptr, unsigned count, const T& value) {
        std::allocator<T> alloc;
        stdext::unchecked_uninitialized_fill_n(ptr, count, value, alloc);
        return ptr + count;
    }
    // RegisterEntry appends null slots; empty is the zero-valued insertion fallback.
    void appendEmpty(const T& empty) {
        if (first && size() < (unsigned)(end-first)) { last = _Ufill(last, 1, T()); }
        else { insert(iterator(last, this), empty); }
    }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& Get(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
};
}
class ScriptVariableNames {
public:
    struct Entry {
        int unk0;
        int id;
        unsigned nameCRC;
        char padC[0x1c];
        Entry* next;
    };
    std::vector<Entry*> entries;
    Entry* buckets[4096];
    static ScriptVariableNames s_instance;
    static void RegisterEntry(Entry* entry);
};
// FUNCTION: 0x004E7EF0
void ScriptVariableNames::RegisterEntry(Entry* entry) {
    Entry* original = entry;
    unsigned hash = original->nameCRC & 0xfff;
    original->next = s_instance.buckets[hash];
    s_instance.buckets[hash] = original;
    int count = s_instance.entries.size();
    if (count <= original->id) {
        Entry* empty = 0;
        do { s_instance.entries.appendEmpty(empty); ++count; } while (count <= original->id);
    }
    s_instance.entries.Get(original->id);
    s_instance.entries.Get(original->id) = original;
}
