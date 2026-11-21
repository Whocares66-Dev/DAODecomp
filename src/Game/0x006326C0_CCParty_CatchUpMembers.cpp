// best attempt, score 35 (0 = match), GPT-6.1 Sol (Codex): Score 35, 328 bytes, zero reference problems. Natural ECDynArray size plus Get(index) and operator[] helpers improved prior 286 to 35. Remaining: +0xA prologue and EBX/EDI this/index swap through +0x5B and +0x131; +0x5F pointer LEA plus null-test instead of MOV/LEA/JMP; +0xBF-0xD6 virtual-call scheduling/registers. Direct reference/default access gives correct this/index roles but 324 bytes and score 225; pointer-return helper plus null fallback gives size 328 and score 35. Tried pointer/base merges, iterator wrappers, const/ref/signed indices, declaration and loop shapes, typed position/out references, expression splitting and helper forms; mostly unchanged 35 or worse. Suspect exact ECDynArray accessor inline shape controls register allocation and branch scheduling.
#include <windows.h>

class CCCreature;
class CCArea;
class CRoom;
class CCParty;
class CClientExoApp;

extern CClientExoApp* g_clientExoApp;

class CClientExoApp {
public:
    int GetControlledCreatureId();
    CCCreature* GetCreatureById(unsigned int id);
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
template<class T> T ECDynArray<T>::s_default;
}

struct Stub {
    char GetByte_0xC();
};

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class CCObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual CCArea* GetArea();
    void SetPosition(const Math::Vector4f* position, bool force);
};

class CCCreature : public CCObject {
public:
    char pad0[0x11c];
    Math::Vector4f field120;
    char pad1[0x41c - 0x130];
    CRoom* field41C;
    int IsStillPerceived(int a, int b, int c, CCArea* area, CRoom* room, const Math::Vector4f* p120, unsigned char* out);
};

class CCParty {
public:
    char pad0[0xa4];
    Stub holdPositions;
    char pad1[0x234 - 0xa5];
    ECBase::ECDynArray<unsigned> activePartyIds;
    bool GetFollowerWouldBeLocation(unsigned int a, unsigned int b, float* out);
    void CatchUpMembers();
};

// FUNCTION: 0x006326C0
void CCParty::CatchUpMembers()
{
    unsigned int uVar6 = 0;
    unsigned int* puVar3;
    if (this->holdPositions.GetByte_0xC() == 0) {
        uVar6 = 0;
        while (uVar6 < activePartyIds.size()) {
            unsigned int id = activePartyIds[uVar6];
            unsigned int ctrl;
            if (g_clientExoApp == 0) {
                ctrl = 0xffffffff;
            } else {
                ctrl = g_clientExoApp->GetControlledCreatureId();
            }
            if (id != ctrl) {
                CCCreature* c = g_clientExoApp->GetCreatureById(id);
                if (c != 0) {
                    CRoom* room = c->field41C;
                    int iVar7;
                    if (g_clientExoApp == 0) {
                        iVar7 = -1;
                    } else {
                        iVar7 = g_clientExoApp->GetControlledCreatureId();
                    }
                    unsigned char local2d;
                    unsigned char* out = &local2d;
                    const Math::Vector4f* position = &c->field120;
                    iVar7 = c->IsStillPerceived(iVar7, 0, 1, c->GetArea(), room, position, out);
                    if (iVar7 == 0) {
                        Math::Vector4f pos;
                        pos.x = 0.0f;
                        pos.y = 0.0f;
                        pos.z = 0.0f;
                        unsigned int ctrl2;
                        if (g_clientExoApp == 0) {
                            ctrl2 = 0xffffffff;
                        } else {
                            ctrl2 = g_clientExoApp->GetControlledCreatureId();
                        }
                        if (this->GetFollowerWouldBeLocation(id, ctrl2, &pos.x)) {
                            c->SetPosition(&pos, false);
                        }
                    }
                }
            }
            uVar6 = uVar6 + 1;
        }
    }
}

