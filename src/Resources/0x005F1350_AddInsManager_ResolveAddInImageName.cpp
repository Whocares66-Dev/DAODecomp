// best attempt, score 8 (0 = match), Claude Haiku 5.5: Score 8 = 0 bytes differ; only the name check fails. Matching shape: nested `if (index >= 0) { int count = begin4; if (begin4 != 0) count = (end8 - begin4)/0x2a4; if (index < count) { bool failed = !Manager()->HasResource(((ECString*)((char*)At(index)+0x70))->operator+(L".dds")); if (failed) { failed = !...operator+(L".png"); if (failed) Assign(L"DefaultAddIn"); } } }`. Key lessons: the count must be `int count = begin4; if (begin4 != 0) count = (end8-begin4)/0x2a4;` (using begin4 in the if, not count) and index must be tested before count is computed (nested form). NAME: 0x004C3420 library name std::operator+ cannot be right because the call is a __thiscall with ecx = ECString at element+0x70 (the same object 0x4C2AD0 ECString::Assign is called on) and two stack args (hidden wstring return pointer, rhs). It is ECBase::ECString::operator+ in this source; a free std::operator+ cannot take ecx as this.
namespace std {
class wstring {
    int pad[7];
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    std::wstring operator+(const wchar_t* s);
    void Assign(const wchar_t* s);
};
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
};
}

namespace ECResMan {
class ResMan {
public:
    bool HasResource(const std::wstring& name);
};
ResMan* __cdecl Manager();
}

class AddInRecord;

class AddInsManager : public ECBase::ECDynArray<AddInRecord> {
public:
    int unk0;
    int begin4;
    int end8;
    void ResolveAddInImageName(int index);
};

// FUNCTION: 0x005F1350
void AddInsManager::ResolveAddInImageName(int index)
{
    if (index >= 0) {
        int count = begin4;
        if (begin4 != 0) {
            count = (end8 - begin4) / 0x2a4;
        }
        if (index < count) {
            bool failed = !ECResMan::Manager()->HasResource(((ECBase::ECString*)((char*)At(index) + 0x70))->operator+(L".dds"));
            if (failed) {
                failed = !ECResMan::Manager()->HasResource(((ECBase::ECString*)((char*)At(index) + 0x70))->operator+(L".png"));
                if (failed) {
                    ((ECBase::ECString*)((char*)At(index) + 0x70))->Assign(L"DefaultAddIn");
                }
            }
        }
    }
}
