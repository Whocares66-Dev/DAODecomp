class GASObject {
public:
    GASObject(int arg);
};
inline void* operator new(unsigned int, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GASAsFunctionObject {
public:
    GASObject* vfunction13(int arg);
};
// FUNCTION: 0x00981AA0
GASObject* GASAsFunctionObject::vfunction13(int arg)
{
    GASObject* p = (GASObject*)GMemory::Alloc(0x30);
    if (p) {
        *(unsigned int*)((char*)p + 4) = 0x56471e89;
        *(unsigned int*)((char*)p + 8) = 0x9fe1234a;
        return new (p) GASObject(arg);
    }
    return 0;
}
