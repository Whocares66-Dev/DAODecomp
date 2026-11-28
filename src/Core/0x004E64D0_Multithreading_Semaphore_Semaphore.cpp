// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: 0 bytes differ,
// all 31 bytes match. Only remaining issue is a reference-name check: the
// checker wants the call named kernel32.dll!CreateSemaphoreW (the address is
// correct, it is the real Win32 CreateSemaphoreW from windows.h). NAME:
// 0x004E64D0 'kernel32.dll!CreateSemaphoreW' is a library-side name format that
// cannot be declared in C++ beyond the windows.h API; the bytes are otherwise
// exact. Handle at +0, no unk0 member (it would shift the handle to +4). Ctor
// shape: handle = CreateSemaphoreW(NULL, initial, maximum, NULL). Candidate for
// 0x004E64D0 Multithreading::Semaphore::Semaphore.
#include <windows.h>

namespace Multithreading
{
class Semaphore
{
  public:
    Semaphore(int initial, int maximum);
    ~Semaphore();
    bool Wait(unsigned int timeoutMs);
    HANDLE handle;
};
} // namespace Multithreading

// FUNCTION: 0x004E64D0
Multithreading::Semaphore::Semaphore(int initial, int maximum)
{
    handle = CreateSemaphoreW(NULL, initial, maximum, NULL);
}
