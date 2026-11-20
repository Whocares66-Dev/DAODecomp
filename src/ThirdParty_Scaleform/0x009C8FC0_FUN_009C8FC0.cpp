class GASColorTransformObject {
public:
    GASColorTransformObject(int arg);
};
inline void* operator new(unsigned int, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GASColorTransformCtorFunction {
public:
    GASColorTransformObject* vfunction13(int arg);
};
// FUNCTION: 0x009C8FC0
GASColorTransformObject* GASColorTransformCtorFunction::vfunction13(int arg)
{
    GASColorTransformObject* p = (GASColorTransformObject*)GMemory::Alloc(0x50);
    if (p) {
        *(unsigned int*)((char*)p + 4) = 0x56471e89;
        *(unsigned int*)((char*)p + 8) = 0x9fe1234a;
        return new (p) GASColorTransformObject(arg);
    }
    return 0;
}
