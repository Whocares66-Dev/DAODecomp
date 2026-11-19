// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ: candidate is byte-identical (void Exchange(LONG v) { InterlockedExchange(&value, v); }, member LONG volatile value at +0). Score 4 from 1 reference problem: checker wants the import named 'kernel32.dll!InterlockedExchange' in namespace::class::member form; the call is the real Win32 InterlockedExchange (address 0x00ADA1E8 correct). NAME: 0x004EBB40 library ref name 'kernel32.dll!InterlockedExchange' is a DLL import label, not a C++ name; cannot be declared truthfully as a free function. Keeper should decide the import naming convention.
#include <windows.h>

namespace Multithreading {
class AtomicInt {
public:
    LONG volatile value;
    void Exchange(LONG v);
};
}

// FUNCTION: 0x004EBB40
void Multithreading::AtomicInt::Exchange(LONG v)
{
    InterlockedExchange(&value, v);
}
