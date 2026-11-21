#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct Ref { int a,b; volatile LONG refs; char data[1]; };
struct Value { unsigned char type; void FUN_00983360(); };
struct Node { char pad[12]; Ref* ref; char pad2[28]; Value value; };
struct GFxLoader { int FUN_0091DD20(const char*, unsigned); };
int** __fastcall FUN_0090F280(int**);
int __fastcall FUN_0090EEA0(void*);
void __fastcall FUN_00913500(void**);
struct Args { int type; Ref* source; Ref* copy; };
void __fastcall FUN_0091DDC0(GFxLoader*, void*, void*, Args*);
bool __cdecl FUN_0094EFC0(int, Ref**, int*);
void __fastcall FUN_00955E30(void*, Ref**, Node*, GFxLoader*, Ref**, int);
// Processes a referenced resource and forwards the resulting value.
// FUNCTION: 0x00956640
void __fastcall FUN_00956640(void* self, void*, Node* node, GFxLoader* loader, Ref** input)
{
    Ref* result;
    FUN_0090F280((int**)&result);
    Node* original = (Node* volatile&)node;
    int tag = 0;
    if (FUN_0090EEA0(&original->ref)) {
        Args args;
        args.source = original->ref;
        args.type = 4;
        InterlockedExchangeAdd(&args.source->refs, 1);
        args.copy = *input;
        InterlockedExchangeAdd(&args.copy->refs, 1);
        FUN_0090F280((int**)&node);
        FUN_0091DDC0(loader, &node, &node, &args);
        const char* filename = (const char*)node + 12;
        int object = loader->FUN_0091DD20(filename, 0);
        if (object) {
            if (original->value.type == 6) {
                if (!FUN_0094EFC0(object, &result, &tag)) original->value.FUN_00983360();
            } else FUN_0094EFC0(object, &result, &tag);
            (*(void (__fastcall **)(int, int))(*(int*)(object + 8) + 4))(object, 0);
        }
        Ref* ptr = (Ref*)node;
        if (InterlockedExchangeAdd(&ptr->refs, -1) - 1 == 0) GMemory::Free(ptr);
        FUN_00913500((void**)&args);
    }
    FUN_00955E30(self, &result, original, loader, &result, tag);
    Ref* last = result;
    if (InterlockedExchangeAdd(&last->refs, -1) - 1 == 0) GMemory::Free(last);
}



