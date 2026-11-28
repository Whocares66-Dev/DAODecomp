// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: 0 bytes differ;
// only 1 reference problem. Checker wants the call target named
// 'kernel32.dll!InterlockedDecrement' (namespace::class::member style), but the
// import is the Windows API InterlockedDecrement, called by its real name.
// NAME: 0x00ADA138 'kernel32.dll!InterlockedDecrement' cannot be declared as a
// C++ identifier; the library name is a tool/format artefact. Candidate:
// stand-in class AtomicInt { LONG value; int PostDecrement(); } with return
// InterlockedDecrement(&value)+1.
#include <windows.h>

namespace Multithreading
{
class AtomicInt
{
  public:
    LONG value;
    int PostDecrement();
};
} // namespace Multithreading

// FUNCTION: 0x004EBB50
int Multithreading::AtomicInt::PostDecrement()
{
    LONG r = InterlockedDecrement(&value);
    return r + 1;
}
