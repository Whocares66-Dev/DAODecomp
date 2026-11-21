extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size();
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    __forceinline T& Checked(unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first+n);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < Count()) return Checked(i);
        return s_default;
    }
};
}

class CCObject {
public:
    char pad0[0x430];
    unsigned char unk430;
    void UpdateGlow();
};

class CCCreature : public CCObject {};
class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    static void __stdcall SetDragSelectHighlight(ECBase::ECDynArray<unsigned int>* param_1, unsigned char param_2);
};

// FUNCTION: 0x0070C900
void __stdcall GameModeExplore::SetDragSelectHighlight(ECBase::ECDynArray<unsigned int>* param_1, unsigned char param_2)
{
    unsigned int i = 0;
    if (param_1->size() > 0) {
        do {
            CCCreature* obj = g_clientExoApp->GetCreatureById((*param_1)[i]);
            if (obj != 0) {
                obj->unk430 = param_2;
                obj->UpdateGlow();
            }
            ++i;
        } while (i < param_1->size());
    }
}
