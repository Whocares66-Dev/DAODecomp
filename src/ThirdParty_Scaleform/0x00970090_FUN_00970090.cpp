class GASButtonObject {
public:
    GASButtonObject(int arg);
};
inline void* operator new(unsigned int, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GASButtonCtorFunction {
public:
    GASButtonObject* vfunction13(int arg);
};
// FUNCTION: 0x00970090
GASButtonObject* GASButtonCtorFunction::vfunction13(int arg)
{
    GASButtonObject* p = (GASButtonObject*)GMemory::Alloc(0x38);
    if (p) {
        *(unsigned int*)((char*)p + 4) = 0x56471e89;
        *(unsigned int*)((char*)p + 8) = 0x9fe1234a;
        return new (p) GASButtonObject(arg);
    }
    return 0;
}
