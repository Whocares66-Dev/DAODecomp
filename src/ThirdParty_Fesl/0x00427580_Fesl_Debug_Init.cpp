#include <windows.h>
#include <stdio.h>
#include <new>
namespace Fesl {
class Allocator {
public:
    virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC();
    virtual void f10(); virtual void f14(); virtual void f18();
    virtual void* Allocate(unsigned, int);
};
class Debug { public: static void Init(); };
}
class PlasmaLogger { public: PlasmaLogger() throw(); };
extern Fesl::Allocator* DAT_00C1D9E0;
extern PlasmaLogger* DAT_00C1D9E8;
// FUNCTION: 0x00427580
void Fesl::Debug::Init()
{
    if (!DAT_00C1D9E8) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) {
            PlasmaLogger* p = (PlasmaLogger*)DAT_00C1D9E0->Allocate(0x40, 0);
            if (p) DAT_00C1D9E8 = new (p) PlasmaLogger;
            else DAT_00C1D9E8 = 0;
        } else {
            OutputDebugStringA("Cannot call Fesl::Debug::Init without first calling Fesl::Allocator::Init\n");
        }
    }
}



