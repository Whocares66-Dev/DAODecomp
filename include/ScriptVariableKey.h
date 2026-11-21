#pragma once
#include <new>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    int pad0;
    union { wchar_t buf[8]; wchar_t* ptr; };
    int length;
    unsigned capacity;
    wstring(const wstring&);
    ~wstring();
};
template<class T> class vector {
public:
    int unk0; T* first; T* last; T* capacity;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline T& operator[](unsigned index) { if (!(index < size())) _invalid_parameter_noinfo(); return *(first + index); }
    __forceinline T& Get(unsigned index) { if (index < size()) return (*this)[index]; return s_default; }
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const ECString& other);
};
}
class ScriptVariableNames {
public:
    struct Entry {
        int unk0[3];
        ECBase::ECString name;
        bool NameEquals_wstring(ECBase::ECString* other);
        const std::wstring& GetName() const;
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
    ScriptVariableKey(void* table, wchar_t* name, int mode);
    void* ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode);
    std::wstring* GetName(std::wstring* outWString);
    void* GetName(std::wstring* outWString) const;
    ECBase::ECString GetName();
    bool operator==(ScriptVariableKey* other);
};
