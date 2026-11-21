extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline T& Get(unsigned index) {
        if (index < size()) return (*this)[index];
        return s_default;
    }
};
}
class ScriptVariableNames {
public:
    struct Entry;
    std::vector<Entry*> entries;
    static ScriptVariableNames s_instance;
};
// Returns the indexed entry from the supplied vector or the singleton, with a default for out-of-range indices.
// FUNCTION: 0x004C08D0
ScriptVariableNames::Entry* FUN_004C08D0(std::vector<ScriptVariableNames::Entry*>* v, unsigned i) {
    if (v) return v->Get(i);
    return ScriptVariableNames::s_instance.entries.Get(i);
}
