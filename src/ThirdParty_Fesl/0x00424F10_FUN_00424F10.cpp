struct FeslPart { void* unk0; void* unk4; int unk8; char unkC; };
struct FeslObject {
    int unk0, unk4; short unk8, unkA;
    int unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28;
    char unk2C; char pad2D[3]; FeslPart part;
    FeslObject& FUN_0041F8D0(const FeslObject&);

};
struct FeslList { int count, first, last; };
struct FeslOwner { char pad0[0x33c4]; FeslList list; int FUN_00424F10(const FeslObject&); };
struct FeslData;
void __fastcall FUN_0041F960(FeslData*);
void* __fastcall FUN_00420DC0(int*, char, unsigned);
extern "C" unsigned __cdecl strlen(const char*);
extern "C" char* __cdecl strncpy(char*, const char*, unsigned);

// Allocates a list object and copies a null-terminated string into it.
// FUNCTION: 0x00424F10
int FeslOwner::FUN_00424F10(const FeslObject& other) {
    const char* src = *(const char**)((const char*)&other + 0xc);
    unsigned length = strlen(src) + 1;
    FeslObject* result = (FeslObject*)FUN_00420DC0((int*)&list, 0, length + 0x40);
    result->FUN_0041F8D0(other);
    char* dest = (char*)result + 0x40;
    FUN_0041F960((FeslData*)result);
    *(char**)((char*)result + 0xc) = dest;
    *(int*)((char*)result + 0x38) = 1;
    strncpy(dest, *(const char**)((const char*)&other + 0xc), length);
    return 0;
}





