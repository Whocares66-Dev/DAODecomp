extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wstring(const wstring&);
};

template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& operator[](unsigned index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }

    __forceinline T& Get(unsigned index) {
        if (index < size())
            return (*this)[index];
        return s_default;
    }
};
}

class ScriptVariableNames {
public:
    struct Entry {
        const std::wstring& GetName() const;
    };
    std::vector<Entry*> entries;
    static ScriptVariableNames s_instance;
};

class ScriptVariableKey {
public:
    ScriptVariableNames* table;
    unsigned mode;
    std::wstring* GetName(std::wstring* outWString);
};

// FUNCTION: 0x00702760
std::wstring* ScriptVariableKey::GetName(std::wstring* outWString)
{
    volatile int tmp = 0;
    ScriptVariableNames* names = table ? table : &ScriptVariableNames::s_instance;
    outWString->std::wstring::wstring(names->entries.Get(mode)->GetName());
    return outWString;
}
