class CodexGroup;
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    int size();
    unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& Checked(unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline CodexGroup*& At(unsigned int i) {
        if (i < Count()) {
            return (CodexGroup*&)Checked(i);
        }
        return (CodexGroup*&)ECBase::ECDynArray<CodexGroup*>::s_default;
    }
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CodexGroup {
public:
    char pad0[0xb8];
    SmartData::Attribute attr;
    void* FindEntry(void* resRef);
};

class Stub {
public:
    std::vector<unsigned int>* GetAddress_0xC();
};

class Journal {
public:
    char pad0[0xbc];
    Stub codexGroups;
    int GetCodexGroup(void* entry);
};

// FUNCTION: 0x006EE300
int Journal::GetCodexGroup(void* entry)
{
    int result = 0;
    std::vector<unsigned int>* v = codexGroups.GetAddress_0xC();
    for (unsigned int i = 0; i < (unsigned int)v->size(); ++i) {
        if (v->At(i) != (CodexGroup*)result) {
            if (v->At(i)->FindEntry(entry) != 0) {
                result = v->At(i)->attr.Get();
                break;
            }
        }
    }
    return result;
}
