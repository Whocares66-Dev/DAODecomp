// Candidate for 0x0076CC90 GameModePartyPicker::GatherStageMarks. Check: python tools/daocheck.py <this file>

#include <windows.h>
#pragma auto_inline(off)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>

#pragma auto_inline(on)
class CCWayPoint;

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first; T* last; T* end;
    int FindOrAppend(unsigned int* value);
};
}

void _invalid_parameter_noinfo();

namespace std {
template<> void vector<void*>::_Tidy();
template<> __forceinline vector<void*>::~vector() { _Tidy(); }
template<> __forceinline unsigned vector<void*>::size() const { if (_Myfirst == 0) return 0; return (unsigned)((int)((char*)_Mylast - (char*)_Myfirst) >> 2); }
template<> void vector<unsigned int>::push_back(const unsigned int&);
template<class A, class B, class C> void _Sort(A first, A last, B ideal, C pred);
}

struct ObjectVector : std::vector<void*> { using std::vector<void*>::_Tidy; };
struct VectorLayout {
    int unk0;
    void** _Myfirst;
    void** _Mylast;
    void** _Myend;
    unsigned size() const {
        if (_Myfirst == 0) return 0;
        return (unsigned)((int)((char*)_Mylast - (char*)_Myfirst) >> 2);
    }
    __forceinline void*& Checked(unsigned idx) {
        if (!(idx < size())) _invalid_parameter_noinfo();
        return _Myfirst[idx];
    }
    __forceinline void** Elem(unsigned idx) {
        if (_Myfirst && idx < size()) return &Checked(idx);
        return (void**)&ECBase::ECDynArray<CCWayPoint*>::s_default;
    }
};
#pragma inline_depth(0)
class ScopedStageName : public std::wstring {
    wchar_t stackBuffer[0];
public:
    __forceinline ScopedStageName(const std::wstring& source) : std::wstring(source) {}
    __forceinline ~ScopedStageName() {}
};
class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};

class CCWayPoint {
public:
    char pad0[0xb8];
    std::wstring name;
};

class SharedCharacterStage {
public:
    std::vector<void*> GetObjectList();
    void* GetObjectList(void* out);
};

class CCModule {
public:
    char pad0[0x388];
    SharedCharacterStage* overrideArea;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;
void _invalid_parameter_noinfo();

struct Pred {
    char c;
};

class GameModePartyPicker {
public:
    char pad0[0xe4];
    ECBase::ECDynArray<unsigned int> v0e4;
    std::vector<unsigned int> v0f4;
    std::vector<unsigned int> v104;
    ECBase::ECDynArray<unsigned int> v114;
    __forceinline bool CountObjects(unsigned int idx);
    void GatherStageMarks();
};

__forceinline bool GameModePartyPicker::CountObjects(unsigned int idx)
{
    bool more;
    CCModule* mod = g_clientExoApp->GetModule();
    SharedCharacterStage* st = mod->overrideArea;
    more = idx < st->GetObjectList().size();
    return more;
}

#pragma strict_gs_check(off)
#pragma inline_depth(0)
// FUNCTION: 0x0076CC90
void GameModePartyPicker::GatherStageMarks()
{
    unsigned int idx = 0;
    unsigned int local50;
    for (; CountObjects(idx); ++idx) {
        unsigned int u7;
        {
            CCModule* mod = g_clientExoApp->GetModule();
            SharedCharacterStage* st = mod->overrideArea;
            VectorLayout objsRaw;
            std::vector<void*>* p = (std::vector<void*>*)st->GetObjectList(&objsRaw);
            u7 = (unsigned int)*((VectorLayout*)p)->Elem(idx);
            local50 = u7;
            ((ObjectVector*)&objsRaw)->_Tidy();
        }
        if (u7 != 0) {
            const std::wstring* source = &((CCWayPoint*)u7)->name;
            ScopedStageName name(*source);
            ECBase::ECString* s = (ECBase::ECString*)&name;
            if (s->EqualsNoCase(L"char_tall", 9)) {
                Core* c = (Core*)&v104;
                if (c->VectorIndexOf(&local50) == -1) {
                    v104.push_back(local50);
                }
            } else if (s->EqualsNoCase(L"char_med", 8)) {
                Core* c = (Core*)&v0f4;
                if (c->VectorIndexOf(&local50) == -1) {
                    v0f4.push_back(local50);
                }
            } else if (s->EqualsNoCase(L"char_short", 10)) {
                v0e4.FindOrAppend(&local50);
            } else if (s->EqualsNoCase(L"char_", 5)) {
                v114.FindOrAppend(&local50);
            }
        }
    }
    void** last = (void**)v0e4.last;
    *(unsigned char*)&local50 = 0;
    if ((void**)v0e4.first > last) _invalid_parameter_noinfo();
    void** first = (void**)v0e4.first;
    if (first > (void**)v0e4.last) _invalid_parameter_noinfo();
    std::_Sort((CCWayPoint**)first, (CCWayPoint**)last, (int)((char*)last - (char*)first) >> 2, *(Pred*)&local50);

    last = (void**)((VectorLayout*)&v0f4)->_Mylast;
    *(unsigned char*)&local50 = 0;
    if ((void**)((VectorLayout*)&v0f4)->_Myfirst > last) _invalid_parameter_noinfo();
    first = (void**)((VectorLayout*)&v0f4)->_Myfirst;
    if (first > (void**)((VectorLayout*)&v0f4)->_Mylast) _invalid_parameter_noinfo();
    std::_Sort((CCWayPoint**)first, (CCWayPoint**)last, (int)((char*)last - (char*)first) >> 2, *(Pred*)&local50);

    last = (void**)((VectorLayout*)&v104)->_Mylast;
    *(unsigned char*)&local50 = 0;
    if ((void**)((VectorLayout*)&v104)->_Myfirst > last) _invalid_parameter_noinfo();
    first = (void**)((VectorLayout*)&v104)->_Myfirst;
    if (first > (void**)((VectorLayout*)&v104)->_Mylast) _invalid_parameter_noinfo();
    std::_Sort((CCWayPoint**)first, (CCWayPoint**)last, (int)((char*)last - (char*)first) >> 2, *(Pred*)&local50);
}







