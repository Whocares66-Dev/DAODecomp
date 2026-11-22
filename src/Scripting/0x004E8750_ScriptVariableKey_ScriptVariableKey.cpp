#include <wchar.h>
#include <intrin.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

// The packet's three verified headers redefine these classes incompatibly.
// These declarations preserve the layouts needed by this function.
namespace ECBase {
class ECString {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    int length;
    unsigned capacity;
    ECString* Assign(const wchar_t*);
};
}

class ScriptVariableNames;

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* capacity;
    static T s_default;

    void push_back(const T&);

    __forceinline unsigned size() const {
        return first == 0 ? 0 : unsigned(last - first);
    }

    __forceinline T& operator[](unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& Get(unsigned i) {
        if (i < size())
            return (*this)[i];
        return s_default;
    }
};
}

class ScriptVariableNames {
public:
    struct Entry {
        int unk0;
        int mode;
        unsigned crc;
        ECBase::ECString name;
        Entry* next;
        bool NameEquals_wcharptr(wchar_t*) const;
    };

    std::vector<Entry*> entries;
    Entry* buckets[4096];
    static ScriptVariableNames s_instance;
    static void RegisterWellKnown();
    static Entry* CreateEntry(ScriptVariableNames*, wchar_t*, unsigned, Entry*);
};

unsigned __cdecl Crc32Wide(void*, int);
extern unsigned char DAT_00C2C108;

__forceinline unsigned StringCRC(ECBase::ECString* str, int n) {
    if (str->capacity >= 8) {
        // Keep the CRC argument setup within the selected storage branch.
        _ReadWriteBarrier();
        str = (ECBase::ECString*)str->ptr;
        return Crc32Wide(str, n);
    }
    return Crc32Wide(str->buf, n);
}

class ScriptVariableKey {
public:
    ScriptVariableNames* table;
    unsigned mode;

    // The original has ordinary member entry semantics and no return-this code.
    void Init(ScriptVariableNames*, wchar_t*, int);
};

// FUNCTION: 0x004E8750
void ScriptVariableKey::Init(ScriptVariableNames* table, wchar_t* name, int mode) {
    int length = wcslen(name);
    if (!DAT_00C2C108)
        ScriptVariableNames::RegisterWellKnown();

    if (!*name) {
        this->mode = 0;
        this->table = 0;
        return;
    }

    this->table = table;
    unsigned bucket = Crc32Wide(name, length);
    ScriptVariableNames* inst = this->table;
    if (!inst)
        inst = &ScriptVariableNames::s_instance;
    bucket &= 0xfff;

    ScriptVariableNames::Entry* e = inst->buckets[bucket];
    while (e) {
        if (e->NameEquals_wcharptr(name) != false) {
            this->mode = e->mode;
            if (mode == 2) {
                ECBase::ECString* str = &e->name;
                str->Assign(name);
                e->crc = StringCRC(str, str->length);
            }
            return;
        }
        e = e->next;
    }

    if (!mode) {
        this->mode = 0;
        return;
    }

    mode = 0;
    inst->entries.push_back(*(ScriptVariableNames::Entry**)&mode);
    this->mode = inst->entries.size() - 1;
    e = ScriptVariableNames::CreateEntry(this->table, name, this->mode,
                                        inst->buckets[bucket]);
    inst->buckets[bucket] = e;
    inst->entries.Get(this->mode) = e;
}
