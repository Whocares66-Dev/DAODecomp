
// From src/ThirdParty_FaceFX/0x00A085C0_OC3Ent_Face_FxFree.cpp
namespace OC3Ent
{
namespace Face
{
    void __cdecl FxFree(void*, unsigned);
}
}
struct Node {
    unsigned char* data;
    int unk4;
    unsigned char first, count;
    short unkA;
    Node* next;
};
struct Pool {
    unsigned size;
    unsigned char count;
    char pad[3];
    Node* head;
};
extern unsigned char DAT_00C3FC54;
extern void(__cdecl* DAT_00C3FC60)(void*, unsigned);
extern Pool DAT_00C3FC68[];
// FUNCTION: 0x00A085C0
void __cdecl OC3Ent::Face::FxFree(void* p, unsigned size)
{
    if (p) {
        if (DAT_00C3FC54) {
            unsigned i;
            i = 0;
            do {
                if (DAT_00C3FC68[i].size >= size)
                    goto found;
                ++i;
            } while (i < 16);
            goto fallback;
        found: {
            Pool* pool = &DAT_00C3FC68[i];
            unsigned unit = pool->size;
            unsigned span = pool->count * unit;
            Node* node = pool->head;
            while (node) {
                if ((unsigned char*)p >= node->data && (unsigned char*)p < node->data + span)
                    goto foundnode;
                node = node->next;
            }
            node = 0;
        foundnode:
            *(unsigned char*)p = node->first;
            unsigned index = ((unsigned char*)p - node->data) / unit;
            ++node->count;
            node->first = index;
            return;
        }
        }
    fallback:
        DAT_00C3FC60(p, size);
    }
}

// From src/ThirdParty_FaceFX/0x00A08AC0_OC3Ent_Face_FxAlloc.cpp
namespace OC3Ent
{
namespace Face
{
    class FxStorage
    {
    public:
        unsigned char* unk0;
        int unk4;
        unsigned char unk8, unk9;
        char padA[2];
        FxStorage* unkC;
        void FUN_00A08540(int, unsigned char);
        __forceinline void* Alloc(unsigned int stride)
        {
            if (!unk9)
                return 0;
            unsigned char* result = unk0 + unk8 * stride;
            unk8 = *result;
            --unk9;
            return result;
        }
    };
    extern unsigned char DAT_00C3FC54;
    extern void*(__cdecl* DAT_00C3FC58)(unsigned int);
    struct FxMemoryPool {
        unsigned int unk0;
        unsigned char unk4;
        char pad5[3];
        FxStorage* unk8;
        __forceinline void* Alloc()
        {
            FxStorage* p = unk8;
            FxStorage* last = 0;
            while (p) {
                if (p->unk9) {
                    return p->Alloc(unk0);
                }
                last = p;
                p = p->unkC;
            }
            p = (FxStorage*)DAT_00C3FC58(16);
            p->unkC = 0;
            last->unkC = p;
            p->FUN_00A08540(unk0, unk4);
            return p->Alloc(unk0);
        }
    };
    extern FxMemoryPool DAT_00C3FC68[16];
    // FUNCTION: 0x00A08AC0
    void* __cdecl FxAlloc(unsigned int size)
    {
        if (DAT_00C3FC54) {
            for (unsigned int i = 0; i < 16; ++i) {
                if (DAT_00C3FC68[i].unk0 >= size) {
                    return DAT_00C3FC68[i].Alloc();
                }
            }
        }
        return DAT_00C3FC58(size);
    }
}
}

// From src/ThirdParty_FaceFX/0x00A09D70_OC3Ent_Face_FxSDKStartup.cpp
namespace OC3Ent
{
namespace Face
{
    class FxClass;
    void FxSDKStartup(int*);
}
}
using OC3Ent::Face::FxClass;
void FUN_00A08650(int*);
void FUN_00A0DD00();
void FUN_00A09B50();
void FUN_00A12450();
void FUN_00A0E830();
void FUN_00A0A210();
extern FxClass* DAT_00C4BDA0;
FxClass* FUN_00A12A70();
extern FxClass* DAT_00C4BDD4;
FxClass* FUN_00A17CB0();
extern FxClass* DAT_00C4BD68;
FxClass* FUN_00A10030();
extern FxClass* DAT_00C4BDA4;
FxClass* FUN_00A12DC0();
extern FxClass* DAT_00C4BDB4;
FxClass* FUN_00A14A50();
extern FxClass* DAT_00C4BDB0;
FxClass* FUN_00A13DB0();
extern FxClass* DAT_00C4BDAC;
FxClass* FUN_00A13CE0();
extern FxClass* DAT_00C4BDA8;
FxClass* FUN_00A13220();
extern FxClass* DAT_00C4BDB8;
FxClass* FUN_00A150F0();
extern FxClass* DAT_00C4BDBC;
FxClass* FUN_00A15320();
extern FxClass* DAT_00C4BDE0;
FxClass* FUN_00A185D0();
extern FxClass* DAT_00C4BDD0;
FxClass* FUN_00A17AA0();
extern FxClass* DAT_00C4BDC0;
FxClass* FUN_00A15510();
extern FxClass* DAT_00C4BDD8;
FxClass* FUN_00A17FD0();
extern FxClass* DAT_00C4BDDC;
FxClass* FUN_00A18400();
extern FxClass* DAT_00C4BDC4;
FxClass* FUN_00A16310();
extern FxClass* DAT_00C4BDC8;
FxClass* FUN_00A17230();
extern FxClass* DAT_00C4BD58;
FxClass* FUN_00A0D1A0();
extern FxClass* DAT_00C4BD4C;
FxClass* FUN_00A0B6F0();
extern FxClass* DAT_00C4BD54;
FxClass* FUN_00A0D880();
extern FxClass* DAT_00C4BD44;
FxClass* FUN_00A0B410();
extern FxClass* DAT_00C4BD50;
FxClass* FUN_00A0B8A0();
extern FxClass* DAT_00C4BDCC;
FxClass* FUN_00A178D0();
// FUNCTION: 0x00A09D70
void OC3Ent::Face::FxSDKStartup(int* p)
{
    FUN_00A08650(p);
    FUN_00A0DD00();
    FUN_00A09B50();
    if (!DAT_00C4BDA0)
        DAT_00C4BDA0 = FUN_00A12A70();
    if (!DAT_00C4BDD4)
        DAT_00C4BDD4 = FUN_00A17CB0();
    if (!DAT_00C4BD68)
        DAT_00C4BD68 = FUN_00A10030();
    if (!DAT_00C4BDA4)
        DAT_00C4BDA4 = FUN_00A12DC0();
    if (!DAT_00C4BDB4)
        DAT_00C4BDB4 = FUN_00A14A50();
    if (!DAT_00C4BDB0)
        DAT_00C4BDB0 = FUN_00A13DB0();
    if (!DAT_00C4BDAC)
        DAT_00C4BDAC = FUN_00A13CE0();
    if (!DAT_00C4BDA8)
        DAT_00C4BDA8 = FUN_00A13220();
    if (!DAT_00C4BDB8)
        DAT_00C4BDB8 = FUN_00A150F0();
    if (!DAT_00C4BDBC)
        DAT_00C4BDBC = FUN_00A15320();
    if (!DAT_00C4BDE0)
        DAT_00C4BDE0 = FUN_00A185D0();
    if (!DAT_00C4BDD0)
        DAT_00C4BDD0 = FUN_00A17AA0();
    if (!DAT_00C4BDC0)
        DAT_00C4BDC0 = FUN_00A15510();
    if (!DAT_00C4BDD8)
        DAT_00C4BDD8 = FUN_00A17FD0();
    if (!DAT_00C4BDDC)
        DAT_00C4BDDC = FUN_00A18400();
    if (!DAT_00C4BDC4)
        DAT_00C4BDC4 = FUN_00A16310();
    if (!DAT_00C4BDC8)
        DAT_00C4BDC8 = FUN_00A17230();
    if (!DAT_00C4BD58)
        DAT_00C4BD58 = FUN_00A0D1A0();
    if (!DAT_00C4BD4C)
        DAT_00C4BD4C = FUN_00A0B6F0();
    if (!DAT_00C4BD54)
        DAT_00C4BD54 = FUN_00A0D880();
    if (!DAT_00C4BD44)
        DAT_00C4BD44 = FUN_00A0B410();
    if (!DAT_00C4BD50)
        DAT_00C4BD50 = FUN_00A0B8A0();
    if (!DAT_00C4BDCC)
        DAT_00C4BDCC = FUN_00A178D0();
    FUN_00A12450();
    FUN_00A0E830();
    FUN_00A0A210();
}

// From src/ThirdParty_FaceFX/0x00A09FF0_OC3Ent_Face_FxLoadFromMemory.cpp
namespace OC3Ent
{
namespace Face
{
    class FxArchiveStoreMemoryNoCopy;
    class FxObject;
    bool __cdecl FxLoadFromMemory(FxObject*, unsigned, unsigned*, int, float);
}
}
OC3Ent::Face::FxArchiveStoreMemoryNoCopy* __cdecl FUN_00A1C490(unsigned, unsigned*);
struct FUN_00A0DE30;
void __fastcall FUN_00A0F8E0(FUN_00A0DE30*);
void __fastcall FUN_00A0FDA0(FUN_00A0DE30*);
struct FaceFXStandIn_00A0DE80 {
    void FUN_00A0DE80(int, float);
};
struct FUN_00A0DE30 {
    int unk00, unk04, unk08;
    unsigned char unk0C;
    int pad10[13];
    FUN_00A0DE30(OC3Ent::Face::FxArchiveStoreMemoryNoCopy*, int, int);
    ~FUN_00A0DE30() { FUN_00A0FDA0(this); }
};
namespace OC3Ent
{
namespace Face
{
    class FxObject
    {
    public:
        virtual void f0();
        virtual void f4();
        virtual void f8();
        virtual void fC(FUN_00A0DE30&);
    };
    // FUNCTION: 0x00A09FF0
    bool __cdecl FxLoadFromMemory(FxObject* obj, unsigned size, unsigned* data, int a, float b)
    {
        if (size) {
            FUN_00A0DE30 archive(FUN_00A1C490(size, data), 0, 0);
            FUN_00A0F8E0(&archive);
            if (archive.unk0C) {
                ((FaceFXStandIn_00A0DE80*)&archive)->FUN_00A0DE80(a, b);
                obj->fC(archive);
                return true;
            }
        }
        return false;
    }
}
}
