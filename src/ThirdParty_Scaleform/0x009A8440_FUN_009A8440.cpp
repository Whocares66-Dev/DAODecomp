// Candidate for 0x009A8440 FUN_009A8440. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GASRectangleObject {
public:
    GASRectangleObject(int arg);
};
inline void* operator new(unsigned int, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GASRectangleCtorFunction {
public:
    GASRectangleObject* vfunction13(int arg);
};
// FUNCTION: 0x009A8440
GASRectangleObject* GASRectangleCtorFunction::vfunction13(int arg)
{
    GASRectangleObject* p = (GASRectangleObject*)GMemory::Alloc(0x30);
    if (p) {
        *(unsigned int*)((char*)p + 4) = 0x56471e89;
        *(unsigned int*)((char*)p + 8) = 0x9fe1234a;
        return new (p) GASRectangleObject(arg);
    }
    return 0;
}
