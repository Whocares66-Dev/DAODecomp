#pragma once
// The address library's Stub: small bodies the linker folded across many
// classes (getters, setters, constant returns, no-ops). The original source
// called each through its own class; until those classes are known, callers
// reach them under the library's name through this one declaration (cluster ST,
// dev/2026-11-24-cluster-ST.md). Each member: its address and the start of its
// body in the exe. Overloads are call shapes of the same body (one 4-byte
// argument as int or as a pointer, ...).

namespace GraphicsStructures
{
class GraphicsStructuresManager;
}

class Stub
{
  public:
    // 0x00555810: jmp GraphicsStructuresManager::Get
    static GraphicsStructures::GraphicsStructuresManager *GraphicsStructuresManager_Get_0x555810();
    // 0x00403C70: lea eax, [ecx + 0xc]; ret
    void *GetAddress_0xC();
    // 0x004137C0: mov al, 1; ret
    bool ReturnTrue();
    // 0x0041CAF0: mov eax, ecx; xor ecx, ecx; mov dword ptr [eax], ecx; mov dword
    // ptr [eax + 4], ecx
    void ZeroDwords_0_4_8();
    // 0x0041CD70: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 8], eax; ret
    // 4
    void SetDword_0x8(int);
    // 0x0041F050: mov eax, dword ptr [ecx + 0x10]; ret
    unsigned int GetDword_0x10();
    // 0x0041F060: mov eax, dword ptr [ecx + 0x14]; ret
    void *GetDword_0x14();
    // 0x0041FCE0: xor eax, eax; cmp dword ptr [ecx + 0x20], eax; setne al; ret
    bool IsDwordSet_0x20();
    // 0x00423ED0: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 0xc], eax;
    // ret 4
    void SetDword_0xC(int);
    void SetDword_0xC(void *);
    // 0x00423EE0: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 0x10], eax;
    // ret 4
    void SetDword_0x10(int);
    void SetDword_0x10(void *);
    // 0x00424060: mov eax, dword ptr [ecx + 0x4c]; ret
    unsigned int GetDword_0x4C();
    // 0x00424090: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 0x54], eax;
    // ret 4
    void SetDword_0x54(int);
    // 0x0042FA20: mov eax, dword ptr [ecx + 0xd0]; ret
    void *GetDword_0xD0();
    // 0x00442940: mov eax, dword ptr [ecx]; mov edx, dword ptr [eax + 4]; jmp edx
    void TailCallVirtual_0x4();
    // 0x00451780: mov eax, ecx; mov dword ptr [eax], 0; ret
    void *ClearDword_0x0() throw();
    static int __cdecl ReturnMaxInt();
    // 0x00455850: ret 4
    void NoOp_4(const char *);
    void NoOp_4(const wchar_t *);
    void NoOp_4(int);
    void NoOp_4(void *);
    // 0x00458A20: push -1; push 0xa70cc3; mov eax, dword ptr fs:[0]; push eax
    void Destroy_Map_WString_0xC_Handle_0x28();
    // 0x004621C0: mov eax, dword ptr [ecx]; ret
    void *GetDword_0x0();
    // 0x00478290: fld dword ptr [ecx + 0xc]; ret
    float GetFloat_0xC();
    // 0x004C4E10: mov eax, dword ptr [esp + 4]; mov eax, dword ptr [eax + 4];
    // ret 4 (TaskPriorityMap::Remove 0x004BCC80 calls it on a zeroed local byte)
    unsigned int GetDword_0x4_OfArg(const void *); // 0x004C4E10
    // 0x004D7C20: mov edx, dword ptr [ecx + 8]; test edx, edx; jne 0x4d7c2e; xor
    // eax, eax
    int GetVectorByteSize_0x8();
    // 0x004DF670: cmp dword ptr [ecx + 8], 0; jne 0x4df684; mov eax, dword ptr
    // [esp + 4]; mov byte ptr [eax
    unsigned int *ListFrontOrDefault(int *);
    void *ListFrontOrDefault(void *);
    // 0x004E13D0: or eax, 0xffffffff; ret
    static int ReturnMinusOne();
    // 0x004F25A0: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 0x18], eax;
    // ret 4
    void SetDword_0x18(int);
    void SetDword_0x18(void *);
    // 0x004F6A90: mov eax, dword ptr [ecx + 0x3c]; ret
    int GetDword_0x3C();
    // 0x00506E30: mov al, byte ptr [ecx + 0x20]; ret
    unsigned char GetByte_0x20();
    // 0x0050FC90: lea eax, [ecx + 0x30]; ret
    void GetAddress_0x30();
    // 0x00533880: sub esp, 0x14; mov eax, dword ptr [esp + 0x18]; mov edx, dword
    // ptr [eax]; mov eax, dword p
    bool MapIntIntInsert(const int &, const int &);
    // 0x00537D70: lea eax, [ecx + 0x90]; ret
    Stub *GetAddress_0x90();
    // 0x00537F80: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 0x64], eax;
    // ret 4
    void SetDword_0x64(int);
    void SetDword_0x64(void *);
    // 0x0054F750: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 0x28], eax;
    // ret 4
    void SetDword_0x28(int);
    // 0x0054F810: mov al, byte ptr [ecx + 0x270]; ret
    bool GetByte_0x270();
    // 0x0054F890: lea eax, [ecx + 0x5c]; ret
    void *GetAddress_0x5C();
    // 0x0055CBE0: mov eax, dword ptr [ecx + 0x848]; ret
    unsigned int GetDword_0x848();
    // 0x00560070: mov eax, dword ptr [ecx + 0x2c0]; ret
    unsigned int GetDword_0x2C0();
    // 0x00566060: mov edx, dword ptr [ecx + 4]; test edx, edx; jne 0x56606a; xor
    // eax, eax
    unsigned int VectorSize_Shift3();
    // 0x004F9390: the address of the field at +0x8 (MaterialObjectRef: the shader
    // holder behind the material)
    void *GetAddress_0x8();
    // 0x004FE8F0: lea eax, [ecx + 0x1c]; ret
    void *GetAddress_0x1C();
    // 0x0057F630: add ecx, 0x1c; jmp 0x4c2ab0
    void *AssignWString_0x1C(const void *);
    // 0x00586420: fld dword ptr [esp + 4]; fstp dword ptr [ecx + 0x1c]; fld dword
    // ptr [esp + 8]; fstp dword
    void SetFloatPair_0x1C(float, float);
    // 0x005BDE60: fld dword ptr [esp + 4]; fstp dword ptr [ecx + 0x10]; fld dword
    // ptr [esp + 8]; fstp dword
    void SetFloatPair_0x10(float, float);
    // 0x005C5E80: xor al, al; ret
    static bool ReturnFalse();
    // 0x005D4540: mov eax, 1; ret 0x10
    int ReturnOne_16(unsigned int, void *, unsigned int, int);
    // 0x00616C20: push ecx; push esi; mov esi, dword ptr [esp + 0xc]; add ecx,
    // 0x1c
    void *GetVectorCopy_0x1C(void *);
    // 0x00616FA0: fld dword ptr [esp + 8]; mov eax, ecx; mov ecx, dword ptr [esp
    // + 4]; fstp dword ptr [eax +
    void *Set_0x00_Float_0x04(unsigned int, float);
    // 0x00616FC0: fldz; mov eax, ecx; fst dword ptr [eax + 8]; mov dword ptr
    // [eax], 0xffffffff
    void Reset_Id_0x00_Floats_0x08_0x0C();
    // 0x00616FE0: xor eax, eax; cmp dword ptr [ecx], -1; setne al; ret
    bool IsIdSet_0x00();
    // 0x0062EE50: sub esp, 0x1c; mov ecx, dword ptr [ecx]; test ecx, ecx; mov
    // dword ptr [esp], 0
    void *CopyPointeeVfunc6Struct24(void *);
    // 0x00640330: mov edx, dword ptr [ecx + 4]; test edx, edx; jne 0x640343; xor
    // eax, eax
    bool VectorEmpty_Shift4();
    // 0x006796E0: mov eax, dword ptr [ecx]; mov eax, dword ptr [eax]; jmp eax
    void *CallVirtualSlot0(unsigned int);
    // 0x006C5280: mov eax, dword ptr [esp + 4]; fld dword ptr [ecx + 0xf0]; fstp
    // dword ptr [eax]; fld dword
    float *GetVector3_0xF0(float *);
    // 0x006EF100: lea eax, [ecx + 4]; ret
    void *GetAddress_0x4();
    // 0x00747B90: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 0x30], eax;
    // ret 4
    void SetDword_0x30(unsigned int);
    // 0x0079AF30: mov eax, ecx; ret
    void *ReturnThis();
    // 0x007B51E0: mov eax, dword ptr [ecx + 8]; ret
    unsigned int GetDword_0x8();
    // 0x007CD350: mov byte ptr [ecx + 0x84], 0; ret
    void ClearByte_0x84();
    // 0x007E9840: push esi; mov esi, ecx; mov eax, dword ptr [esi + 0xc]; test
    // eax, eax
    void FreeBuffer_0xC();
    // 0x00837BF0: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 4], eax; ret
    // 4
    void SetDword_0x4(int);
    void SetDword_0x4(void *);
    // 0x00838210: mov al, byte ptr [ecx + 0xc]; ret
    unsigned char GetByte_0xC();
    // 0x00844F90: mov eax, dword ptr [ecx + 0xac]; ret
    int GetDword_0xAC();
    // 0x00844FA0: mov eax, dword ptr [ecx + 0xa0]; ret
    unsigned int GetDword_0xA0();
    // 0x00868040: mov eax, dword ptr [ecx]; mov eax, dword ptr [eax + 0xc]; jmp
    // eax
    void TailCallVirtual_0xC(void *);
    // 0x0086E0F0: mov eax, dword ptr [ecx + 0xc0]; ret
    void *GetDword_0xC0();
    // 0x0087DE40: lea eax, [ecx + 0x150]; ret
    void *GetAddress_0x150();
    // 0x00880550: mov edx, dword ptr [ecx]; mov eax, dword ptr [esp + 4]; mov
    // ecx, dword ptr [ecx + 4]; mov
    unsigned int *GetQword_0x0(unsigned int *);
    // 0x0089AF90: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 0x6c], eax;
    // ret 4
    void SetDword_0x6C(int);
    // 0x0089AFA0: mov eax, dword ptr [esp + 4]; mov dword ptr [ecx + 0x70], eax;
    // ret 4
    void SetDword_0x70(int);
    // 0x008C9290: mov eax, ecx; mov ecx, dword ptr [esp + 4]; mov dword ptr
    // [eax], ecx; ret 4
    void *SetDword_0x0(unsigned int);
    // 0x0091FC50: xor al, al; ret 4
    bool ReturnFalse_4(void *);
    // 0x009601A0: mov eax, dword ptr [ecx + 0x20]; ret
    unsigned int GetDword_0x20();
    // 0x00A12A40: mov eax, ecx; mov ecx, dword ptr [esp + 4]; mov edx, dword ptr
    // [ecx]; mov dword ptr [eax],
    int *CopyDword(int);
    void *CopyDword(const unsigned int *);
    // 0x00A222A0: mov eax, dword ptr [ecx + 4]; ret
    void *GetDword_0x4();
    // 0x00A2CFF0: mov eax, ecx; xor ecx, ecx; mov dword ptr [eax], ecx; mov dword
    // ptr [eax + 4], ecx
    Stub *ClearFiveDwords();
    // 0x00A53690: mov eax, dword ptr [ecx + 0x34]; ret
    int GetDword_0x34();
    // 0x00A55D20: fld dword ptr [esp + 4]; fstp dword ptr [ecx + 0x24]; fld dword
    // ptr [esp + 8]; fstp dword
    void SetFloat2_0x24(float, float);
    // 0x00AD53C0: ret
    void NoOp();
    static void NoOp(int);
    static void NoOp(int, const char *);
    static void NoOp(int, const void *);
    static void NoOp(int, int);
    static void NoOp(int, void *);
    // the nested view some callers use for TailCallVirtual_0xC 0x00868040 (as
    // SmartData/IAttribute.h declared it)
    class TailCallVirtual
    {
      public:
        void TailCallVirtual_0xC(void *owner);
    };
};
