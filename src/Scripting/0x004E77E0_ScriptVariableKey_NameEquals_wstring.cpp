extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
class ECString {
public:
    int unk0[7];
    bool operator==(const ECString& other);
};
}
extern ECBase::ECString g_emptyString;
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* capacity;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline T& operator[](unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return *(first + index);
    }
    __forceinline T& Get(unsigned index) {
        if (index < size()) return (*this)[index];
        return s_default;
    }
};
}
class ScriptVariableNames {
public:
    struct Entry {
        int unk0[3];
        ECBase::ECString name;
        bool NameEquals_wstring(ECBase::ECString* other);
    };
    std::vector<Entry*> entries;
    static ScriptVariableNames s_instance;
    __forceinline Entry* GetEntry(unsigned index) { return entries.Get(index); }
};
class ScriptVariableKey {
public:
    ScriptVariableNames* table;
    unsigned mode;
    bool NameEquals_wstring(ECBase::ECString* other);
};
// FUNCTION: 0x004E77E0
bool ScriptVariableKey::NameEquals_wstring(ECBase::ECString* other) {
    if (mode == 0 && table == 0)
        return other->operator==(g_emptyString);
    return (table ? table : &ScriptVariableNames::s_instance)->GetEntry(mode)->NameEquals_wstring(other);
}
