class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GNewOverrideBase {
public:
    static void __cdecl operator delete(void* ptr);
};

// FUNCTION: 0x00416D70
void __cdecl GNewOverrideBase::operator delete(void* ptr)
{
    GMemory::Free(ptr);
}
