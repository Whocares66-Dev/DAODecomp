#include "GUI/GUIPaperdoll/Command.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <windows.h>
#include <ResourceHandle.h>

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned Size() const {
        struct Range { T* first; T* last; };
        const Range& range = *reinterpret_cast<const Range*>(&this->_Myfirst);
        unsigned count = 0;
        T* begin = range.first;
        if (begin) {
            T* end = range.last;
            count = unsigned(end - begin);
        }
        return count;
    }
    __forceinline T* At(unsigned i) {
        if (i < this->size()) {
            T* slot = &std::vector<T>::operator[](i);
            _ReadWriteBarrier();
            return slot;
        }
        return &s_default;
    }
    void DeleteAllVirtual(unsigned char freeStorage);
};
}

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& o);
    int pad[7];
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int pad[2];
    void* GetStructFieldRef(BlockRef* out, unsigned int fieldId);
    void ResizeList(unsigned int n);
    void SetListUInt8(unsigned int index, unsigned char* value);
};
}

class __declspec(align(16)) CAppearance {
public:
    CAppearance();
    virtual ~CAppearance();
    char pad[0x1EC];
    void CopyFrom(CAppearance* src);
    void SizeFromAprBase(unsigned short type);
};

namespace GraphicsStructures { class Object {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56();
    virtual const ResourceHandle& GetMorphSafePointer();
}; }

class AnimBase {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37();
    virtual void s38();
};

class AnimHolder {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual AnimBase* GetAnim();
};

class CCObject {
public:
    void* GetModelObject();
};

namespace SmartData {
class Attribute {
public:
    int unk0;
    CCObject* Get();
};
}

class CCCreature {
public:
    char pad0[0x70];
    AnimHolder obj70;
    char pad1[0x7b0 - 0x74];
    CAppearance* app7b0;
    unsigned char flag7b4;
    void SetAppearance(CAppearance* appearance, int b, int c, int d);
};

class SaveGame {
public:
    Gff4::BlockRef GetPlayerCharCharStruct();
};

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad118[0x14c-0x118];
    SaveGame* saveGame;
};
extern CClientExoApp* g_clientExoApp;

namespace GraphicsStructures {
class Morph {
public:
    int pad[2];
    std::wstring name;
    void Write(unsigned int platformTag, void** outData, unsigned int* outSize);
};
}

namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(void* object);
    ~SynchSafePointer() { Release(); }
    void operator=(const ResourceHandle& r) { ResourceHandle::operator=(r); }
    void Release();
    T* Get();
};
}

namespace GUI {
namespace GUIPaperdoll {
class CommandCreateMorph;
// The verified command scope is a namespace; keep the paperdoll state in it.
class GUIPaperdoll {
public:
    char pad0[0x58];
    CCCreature* field58;
    SmartData::Attribute attr5c;
    char pad1[0x2dc - 0x60];
    ECBase::ECDynArray<Command*> commands2dc;
    CommandCreateMorph* lastMorph;
    void CommitHeadMorph();
};
}
}

__forceinline AnimBase* GetAnimation(CCCreature* creature) {
    _ReadWriteBarrier();
    return creature->obj70.GetAnim();
}

// FUNCTION: 0x00803000
void GUI::GUIPaperdoll::GUIPaperdoll::CommitHeadMorph()
{
    if (attr5c.Get() != 0) {
        unsigned int i = 0;
        ECBase::ECDynArray<Command*>& arr = commands2dc;
        while (i < arr.Size()) {
            if (!*(reinterpret_cast<const bool*>(*arr.At(i)) + 4)) {
                (*arr.At(i))->Execute();
            }
            (*arr.At(i))->Finish();
            i++;
        }
        commands2dc.DeleteAllVirtual(0);
        lastMorph = 0;
        struct MorphData {
            Multithreading::SynchSafePointer<GraphicsStructures::Morph> sp;
            void* outData;
            __forceinline MorphData() : sp(0) {}
        } data;
        Multithreading::SynchSafePointer<GraphicsStructures::Morph>& sp = data.sp;
        CCObject* o = attr5c.Get();
        void* m = o->GetModelObject();
        GraphicsStructures::Object* mo = (GraphicsStructures::Object*)(m != 0 ? (char*)m - 8 : 0);
        sp = mo->GetMorphSafePointer();
        if (sp.target != 0) {
            data.outData = 0;
            {
                std::wstring name(L"Head_Morph");
                GraphicsStructures::Morph* morph = sp.Get();
                morph->name = name;
            }
            unsigned int outSize;
            sp.Get()->Write(0x20204350, &data.outData, &outSize);
            SaveGame* save = g_clientExoApp->saveGame;
            Gff4::BlockRef playerChar = save->GetPlayerCharCharStruct();
            Gff4::BlockRef morphBytes;
            if (playerChar.a != 0) {
                playerChar.GetStructFieldRef(&morphBytes, 0x4236);
                if (morphBytes.a != 0) {
                    morphBytes.ResizeList(outSize);
                    unsigned int k = 0;
                    if (outSize > 0) {
                        do {
                            morphBytes.SetListUInt8(k, static_cast<unsigned char*>(data.outData) + k);
                            k++;
                        } while (k < outSize);
                    }
                }
            }
            if (field58 != 0) {
                GameModeController* gmc = g_clientExoApp->gameModeController;
                if (gmc->GetGameMode() == 0xb) {
                    CCCreature* creature = field58;
                    creature->flag7b4 = 1;
                }
                CAppearance app;
                CAppearance* source = field58->app7b0;
                app.CopyFrom(source);
                AnimBase* p = GetAnimation(field58);
                p->s38();
                field58->app7b0->SizeFromAprBase(0);
                field58->SetAppearance(&app, 0, 0, 0);
            }
        }
    }
}
