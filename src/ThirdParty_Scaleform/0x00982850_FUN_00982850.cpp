namespace GMemory { void* __stdcall Alloc(unsigned int size); }

class GASCFunctionObject {
public:
    int pad[7];
    GASCFunctionObject(int);
    int unk30;
};

__forceinline void* operator new(unsigned int, void* where) { return where; }

// Allocates a 0x34-byte GASCFunctionObject, stamps two tag words, constructs it and returns it (0 on allocation failure).
// FUNCTION: 0x00982850
GASCFunctionObject* __stdcall FUN_00982850(int)
{
    GASCFunctionObject* p = (GASCFunctionObject*)GMemory::Alloc(0x34);
    if (p != 0) {
        ((unsigned int*)p)[1] = 0x56471e89;
        ((unsigned int*)p)[2] = 0x9fe1234a;
        return new (p) GASCFunctionObject(0);
    }
    return 0;
}
