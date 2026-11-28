#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxMemoryAllocationPolicy.h"

namespace OC3Ent
{
namespace Face
{

void FUN_00A08650(const FxMemoryAllocationPolicy *);
void FUN_00A0DD00();
void FUN_00A09B50();
void FUN_00A12450();
void FUN_00A0E830();
void FUN_00A0A210();
extern FxClass *DAT_00C4BDA0;
FxClass *FUN_00A12A70();
extern FxClass *DAT_00C4BDD4;
FxClass *FUN_00A17CB0();
extern FxClass *DAT_00C4BD68;
FxClass *FUN_00A10030();
extern FxClass *DAT_00C4BDA4;
FxClass *FUN_00A12DC0();
extern FxClass *DAT_00C4BDB4;
FxClass *FUN_00A14A50();
extern FxClass *DAT_00C4BDB0;
FxClass *FUN_00A13DB0();
extern FxClass *DAT_00C4BDAC;
FxClass *FUN_00A13CE0();
extern FxClass *DAT_00C4BDA8;
FxClass *FUN_00A13220();
extern FxClass *DAT_00C4BDB8;
FxClass *FUN_00A150F0();
extern FxClass *DAT_00C4BDBC;
FxClass *FUN_00A15320();
extern FxClass *DAT_00C4BDE0;
FxClass *FUN_00A185D0();
extern FxClass *DAT_00C4BDD0;
FxClass *FUN_00A17AA0();
extern FxClass *DAT_00C4BDC0;
FxClass *FUN_00A15510();
extern FxClass *DAT_00C4BDD8;
FxClass *FUN_00A17FD0();
extern FxClass *DAT_00C4BDDC;
FxClass *FUN_00A18400();
extern FxClass *DAT_00C4BDC4;
FxClass *FUN_00A16310();
extern FxClass *DAT_00C4BDC8;
FxClass *FUN_00A17230();
extern FxClass *DAT_00C4BD58;
FxClass *FUN_00A0D1A0();
extern FxClass *DAT_00C4BD4C;
FxClass *FUN_00A0B6F0();
extern FxClass *DAT_00C4BD54;
FxClass *FUN_00A0D880();
extern FxClass *DAT_00C4BD44;
FxClass *FUN_00A0B410();
extern FxClass *DAT_00C4BD50;
FxClass *FUN_00A0B8A0();
extern FxClass *DAT_00C4BDCC;
FxClass *FUN_00A178D0();
void FUN_00A08590();
void FUN_00A09BB0();
void FUN_00A0B4D0();
void FUN_00A0DD80();
void FUN_00A0FE40();
void FUN_00A12960();

extern const char DAT_00B5728C[];

// FUNCTION: 0x00A09D70
void FxSDKStartup(const FxMemoryAllocationPolicy *p)
{
    FUN_00A08650(p);
    FUN_00A0DD00();
    FUN_00A09B50();
    if (!DAT_00C4BDA0)
        DAT_00C4BDA0 = FUN_00A12A70();
    if (!DAT_00C4BDD4)
        DAT_00C4BDD4 = FUN_00A17CB0();
    if (!DAT_00C4BD68)
        DAT_00C4BD68 = FUN_00A10030();
    if (!DAT_00C4BDA4)
        DAT_00C4BDA4 = FUN_00A12DC0();
    if (!DAT_00C4BDB4)
        DAT_00C4BDB4 = FUN_00A14A50();
    if (!DAT_00C4BDB0)
        DAT_00C4BDB0 = FUN_00A13DB0();
    if (!DAT_00C4BDAC)
        DAT_00C4BDAC = FUN_00A13CE0();
    if (!DAT_00C4BDA8)
        DAT_00C4BDA8 = FUN_00A13220();
    if (!DAT_00C4BDB8)
        DAT_00C4BDB8 = FUN_00A150F0();
    if (!DAT_00C4BDBC)
        DAT_00C4BDBC = FUN_00A15320();
    if (!DAT_00C4BDE0)
        DAT_00C4BDE0 = FUN_00A185D0();
    if (!DAT_00C4BDD0)
        DAT_00C4BDD0 = FUN_00A17AA0();
    if (!DAT_00C4BDC0)
        DAT_00C4BDC0 = FUN_00A15510();
    if (!DAT_00C4BDD8)
        DAT_00C4BDD8 = FUN_00A17FD0();
    if (!DAT_00C4BDDC)
        DAT_00C4BDDC = FUN_00A18400();
    if (!DAT_00C4BDC4)
        DAT_00C4BDC4 = FUN_00A16310();
    if (!DAT_00C4BDC8)
        DAT_00C4BDC8 = FUN_00A17230();
    if (!DAT_00C4BD58)
        DAT_00C4BD58 = FUN_00A0D1A0();
    if (!DAT_00C4BD4C)
        DAT_00C4BD4C = FUN_00A0B6F0();
    if (!DAT_00C4BD54)
        DAT_00C4BD54 = FUN_00A0D880();
    if (!DAT_00C4BD44)
        DAT_00C4BD44 = FUN_00A0B410();
    if (!DAT_00C4BD50)
        DAT_00C4BD50 = FUN_00A0B8A0();
    if (!DAT_00C4BDCC)
        DAT_00C4BDCC = FUN_00A178D0();
    FUN_00A12450();
    FUN_00A0E830();
    FUN_00A0A210();
}

// FUNCTION: 0x00A09F50
void FxSDKShutdown()
{
    FUN_00A0B4D0();
    FUN_00A0FE40();
    FUN_00A12960();
    FUN_00A09BB0();
    FUN_00A0DD80();
    FUN_00A08590();
}

// FUNCTION: 0x00A09F70
unsigned int __cdecl FUN_00A09F70()
{
    return 1710;
}

// FUNCTION: 0x00A09F80
unsigned int __cdecl FUN_00A09F80()
{
    return 1000;
}

// FUNCTION: 0x00A09F90
OC3Ent::Face::FxString *FUN_00A09F90(OC3Ent::Face::FxString *p)
{
    volatile int zero;
    __assume(p != 0);
    zero = 0;
    p->OC3Ent::Face::FxString::FxString(DAT_00B5728C, -1);
    return p;
}

// FUNCTION: 0x00A09FC0
void *FUN_00A09FC0(OC3Ent::Face::FxString *out)
{
    volatile int zero = 0;
    out->OC3Ent::Face::FxString::FxString("Bioware Edmonton Project", -1);
    return out;
}

} // namespace Face
} // namespace OC3Ent
