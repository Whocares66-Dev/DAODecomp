#include <intrin.h>
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_WriteBarrier)

struct GASGlobalContext;
struct GASStringContext;
struct GASFunctionRef;
GASFunctionRef* FUN_009B8FB0(GASFunctionRef*, GASGlobalContext*);

struct GASStringNode {
    int unk0[3];
    int refs;
    unsigned hash;
};
struct GASString { GASStringNode* node; };

struct RefObject;
struct RefOps {
    void (__thiscall *addRef)(RefObject*);
    void (__fastcall *release)(RefObject*, int);
};
struct RefObject { int unk0[2]; RefOps* ops; };

typedef GASFunctionRef* (*Factory)(GASFunctionRef*, GASGlobalContext*);
struct Binding { Factory create; RefObject* owner; };
struct Pair { const GASString* key; const Binding* binding; };
struct GASObject : GRefCountBase<GASObject>, GASObjectInterface {};
struct FactoryTable { void FUN_00927C90(const Pair&, unsigned); };

// Registers the Array factory and sets the class-name value on the package object.
// FUNCTION: 0x0093AD80
// The verified context has no registration member declaration. Keep the original
// thiscall ABI through ECX and two stack arguments, with EDX unused.
__declspec(naked) void __fastcall FUN_0093AD80(GASGlobalContext*, void*, GASStringContext*, GASObject*) {
    __asm {
        sub esp, 1ch
        push esi
        lea esi, [ecx + 18h]
        mov eax, esi
        mov dword ptr [esp + 8], offset FUN_009B8FB0
        mov dword ptr [esp + 0ch], 0
        mov dword ptr [esp + 10h], eax
        mov eax, [eax]
        lea edx, [esp + 8]
        mov dword ptr [esp + 14h], edx
        mov edx, [eax + 10h]
        push edx
        lea eax, [esp + 14h]
        push eax
        add ecx, 278h
        call FactoryTable::FUN_00927C90
        mov ecx, [esp + 0ch]
        test ecx, ecx
        je released
        mov eax, [ecx + 8]
        mov eax, [eax + 4]
        xor edx, edx
        call eax
    released:
        mov eax, [esi]
        mov ecx, [esp + 28h]
        mov dword ptr [esp + 14h], eax
        mov byte ptr [esp + 7], 0
        mov byte ptr [esp + 10h], 11
        add dword ptr [eax + 0ch], 1
        // GASObjectInterface::vf12 occupies vtable offset 0x30.
        mov edx, [ecx + 10h]
        mov edx, [edx + 30h]
        lea eax, [esp + 7]
        push eax
        lea eax, [esp + 14h]
        push eax
        mov eax, [esp + 2ch]
        add ecx, 10h
        push esi
        push eax
        call edx
        cmp byte ptr [esp + 10h], 5
        pop esi
        jb done
        lea ecx, [esp + 0ch]
        call GASValue::FUN_00983360
    done:
        add esp, 1ch
        ret 8
    }
}
