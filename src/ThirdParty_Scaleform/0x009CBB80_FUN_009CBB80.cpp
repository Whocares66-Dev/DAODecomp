class GASExternalInterface {
public:
    GASExternalInterface(int arg);
};
inline void* operator new(unsigned int, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GASExternalInterfaceCtorFunction {
public:
    GASExternalInterface* vfunction13(int arg);
};
// FUNCTION: 0x009CBB80
GASExternalInterface* GASExternalInterfaceCtorFunction::vfunction13(int arg)
{
    GASExternalInterface* p = (GASExternalInterface*)GMemory::Alloc(0x30);
    if (p) {
        *(unsigned int*)((char*)p + 4) = 0x56471e89;
        *(unsigned int*)((char*)p + 8) = 0x9fe1234a;
        return new (p) GASExternalInterface(arg);
    }
    return 0;
}
