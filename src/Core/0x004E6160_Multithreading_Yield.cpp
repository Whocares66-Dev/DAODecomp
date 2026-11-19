extern "C" __declspec(dllimport) int __stdcall SwitchToThread();
namespace Multithreading {
int Yield();
}
// FUNCTION: 0x004E6160
int Multithreading::Yield()
{
    return ::SwitchToThread();
}
