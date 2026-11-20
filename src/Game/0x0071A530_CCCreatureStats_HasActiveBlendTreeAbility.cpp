namespace std {
    class wstring {
    public:
        char raw[0x1c];
        wstring();
        ~wstring();
    };
}

class CRules {
public:
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};

extern CRules* g_rules;

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
    template<class T> class ECDynArray {
    public:
        int unk0;
        T* first;
        T* last;
        T* end;
        static T s_default;
        unsigned int Count() const {
            return first == 0 ? 0 : (unsigned int)(last - first);
        }
        T& vec_at(unsigned int i) {
            if (!(i < Count())) {
                _invalid_parameter_noinfo();
            }
            return first[i];
        }
        T& operator[](unsigned int i) {
            if (i < Count()) {
                return vec_at(i);
            }
            return s_default;
        }
    };
}

class CCCreatureStats {
public:
    char pad0[0xf8];
    ECBase::ECDynArray<int> activeModalAbilities;
    unsigned char HasActiveBlendTreeAbility();
};

// FUNCTION: 0x0071A530
unsigned char CCCreatureStats::HasActiveBlendTreeAbility() {
    std::wstring s;
    for (unsigned int i = 0; i < activeModalAbilities.Count(); ++i) {
        g_rules->GetString(1, activeModalAbilities[i], 0x70f463fa, &s);
        if (((unsigned*)&s)[5] > 0) {
            return true;
        }
    }
    return false;
}
