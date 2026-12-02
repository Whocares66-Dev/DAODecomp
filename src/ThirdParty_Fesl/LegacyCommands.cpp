#include "Fesl/LegacyCommand.h"
#include "Fesl/FeslUnknown_00428B40.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_0041CBB0.h"
#include "Fesl/TitleParameters.h"
#include "DirtySDK/TagField.h"

extern const char *DAT_00BF1490;

extern unsigned char DAT_00c1da04;
extern int DAT_00bf13a8;
extern char DAT_00adff52;

extern Fesl::LegacyCommand DAT_00bf1b70[51];

extern const char *DAT_00BF1494;
extern const char *DAT_00BF1484;
extern const char *PTR_s_localizedMessage_00bf1488;
extern Fesl::TitleParameters *DAT_00C1DA08;

// FUNCTION: 0x0041E160
int FUN_0041E160(unsigned value)
{
    switch (value)
    {
    case 1:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 8:
        return 3;
    case 16:
        return 4;
    case 32:
        return 5;
    case 64:
        return 6;
    default:
        return 0;
    }
}

// FUNCTION: 0x00420A30
int __stdcall FUN_00420A30(Fesl::FeslUnknown_0041F960 *fields)
{
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40(DAT_00BF1490));
    if (value)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// FUNCTION: 0x00420A60
int __stdcall FUN_00420A60(const Fesl::FeslUnknown_0041F960 *fields)
{
    return fields->GetFlags();
}

// FUNCTION: 0x00420A80
int __stdcall FUN_00420A80(int, unsigned char enabled, int)
{
    int result = 0;
    if (enabled != result)
        result = 0x40000000;
    return result;
}

// FUNCTION: 0x00420A90
int __stdcall FUN_00420A90(Fesl::FeslUnknown_0041F960 *fields)
{
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40(DAT_00BF1494));
    if (value)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// FUNCTION: 0x00420AC0
unsigned __stdcall FUN_00420AC0(const Fesl::FeslUnknown_0041F960 *fields)
{
    unsigned value = fields->GetFlags();
    unsigned mask = (value & 0x40000000u) ? 0xffffffffu : 0u;
    return ~mask & value;
}

// FUNCTION: 0x00420AE0
int __stdcall FUN_00420AE0(const Fesl::FeslUnknown_0041F960 *fields, char enabled, int)
{
    int value = fields->GetFlags();
    if (value == 0 && enabled != 0)
        value = 0x40000000;
    return value;
}

// FUNCTION: 0x00420B00
unsigned __stdcall FUN_00420B00(const Fesl::FeslUnknown_0041F960 *fields)
{
    return fields->GetFlags() >> 30 & 1;
}

// FUNCTION: 0x004238B0
void Fesl::FeslUnknown_00428B40::FUN_004238B0()
{
    if (!DAT_00c1da04)
    {
        int v = DAT_00bf13a8;
        const char *p = &DAT_00adff52;
        DAT_00bf1b70[0].context = v;
        DAT_00bf1b70[0].code = 0x434f4e4e;
        DAT_00bf1b70[0].name = p;
        DAT_00bf1b70[1].context = v;
        DAT_00bf1b70[1].code = 0x55534552;
        DAT_00bf1b70[1].name = p;
        DAT_00bf1b70[2].context = v;
        DAT_00bf1b70[2].code = 0x524c5354;
        DAT_00bf1b70[2].name = p;
        DAT_00bf1b70[3].context = v;
        DAT_00bf1b70[3].code = 0x52444154;
        DAT_00bf1b70[3].name = p;
        DAT_00bf1b70[4].context = v;
        DAT_00bf1b70[4].code = 0x4c4c5354;
        DAT_00bf1b70[4].name = p;
        DAT_00bf1b70[5].context = v;
        DAT_00bf1b70[5].code = 0x4c444154;
        DAT_00bf1b70[5].name = p;
        DAT_00bf1b70[6].context = v;
        DAT_00bf1b70[6].code = 0x474c5354;
        DAT_00bf1b70[6].name = p;
        DAT_00bf1b70[7].context = v;
        DAT_00bf1b70[7].code = 0x47444154;
        DAT_00bf1b70[7].name = p;
        DAT_00bf1b70[8].context = v;
        DAT_00bf1b70[8].code = 0x47444554;
        DAT_00bf1b70[8].name = p;
        DAT_00bf1b70[9].context = v;
        DAT_00bf1b70[9].code = 0x50444154;
        DAT_00bf1b70[9].name = p;
        DAT_00bf1b70[10].context = v;
        DAT_00bf1b70[10].code = 0x4347414d;
        DAT_00bf1b70[10].name = p;
        DAT_00bf1b70[11].context = v;
        DAT_00bf1b70[11].code = 0x5547414d;
        DAT_00bf1b70[11].name = p;
        DAT_00bf1b70[12].context = v;
        DAT_00bf1b70[12].code = 0x55474445;
        DAT_00bf1b70[12].name = p;
        DAT_00bf1b70[13].context = v;
        DAT_00bf1b70[13].code = 0x55504c41;
        DAT_00bf1b70[13].name = p;
        DAT_00bf1b70[14].context = v;
        DAT_00bf1b70[14].code = 0x55425241;
        DAT_00bf1b70[14].name = p;
        DAT_00bf1b70[15].context = v;
        DAT_00bf1b70[15].code = 0x4547414d;
        DAT_00bf1b70[15].name = p;
        DAT_00bf1b70[16].context = v;
        DAT_00bf1b70[16].code = 0x45474547;
        DAT_00bf1b70[16].name = p;
        DAT_00bf1b70[17].context = v;
        DAT_00bf1b70[17].code = 0x45434e4c;
        DAT_00bf1b70[17].name = p;
        DAT_00bf1b70[18].context = v;
        DAT_00bf1b70[18].code = 0x45475251;
        DAT_00bf1b70[18].name = p;
        DAT_00bf1b70[19].context = v;
        DAT_00bf1b70[19].code = 0x45475253;
        DAT_00bf1b70[19].name = p;
        DAT_00bf1b70[20].context = v;
        DAT_00bf1b70[20].code = 0x514c454e;
        DAT_00bf1b70[20].name = p;
        DAT_00bf1b70[21].context = v;
        DAT_00bf1b70[21].code = 0x50454e54;
        DAT_00bf1b70[21].name = p;
        DAT_00bf1b70[22].context = v;
        DAT_00bf1b70[22].code = 0x504c5654;
        DAT_00bf1b70[22].name = p;
        DAT_00bf1b70[23].context = v;
        DAT_00bf1b70[23].code = 0x5247414d;
        DAT_00bf1b70[23].name = p;
        DAT_00bf1b70[24].context = v;
        DAT_00bf1b70[24].code = 0x50494e47;
        DAT_00bf1b70[24].name = p;
        DAT_00bf1b70[25].context = v;
        DAT_00bf1b70[25].code = 0x484f4d47;
        DAT_00bf1b70[25].name = p;
        DAT_00bf1b70[26].context = v;
        DAT_00bf1b70[26].code = 0x484d5251;
        DAT_00bf1b70[26].name = p;
        DAT_00bf1b70[27].context = v;
        DAT_00bf1b70[27].code = 0x4b49434b;
        DAT_00bf1b70[27].name = p;
        DAT_00bf1b70[28].context = v;
        DAT_00bf1b70[28].code = 0x4752454d;
        DAT_00bf1b70[28].name = p;
        DAT_00bf1b70[29].context = v;
        DAT_00bf1b70[29].code = 0x4b47414d;
        DAT_00bf1b70[29].name = p;
        DAT_00bf1b70[30].context = v;
        DAT_00bf1b70[30].code = 0x41425553;
        DAT_00bf1b70[30].name = p;
        DAT_00bf1b70[31].context = v;
        DAT_00bf1b70[31].code = 0x44495343;
        DAT_00bf1b70[31].name = p;
        DAT_00bf1b70[32].context = v;
        DAT_00bf1b70[32].code = 0x52455356;
        DAT_00bf1b70[32].name = p;
        DAT_00bf1b70[33].context = v;
        DAT_00bf1b70[33].code = 0x4b454550;
        DAT_00bf1b70[33].name = p;
        DAT_00bf1b70[34].context = v;
        DAT_00bf1b70[34].code = 0x4847414d;
        DAT_00bf1b70[34].name = p;
        DAT_00bf1b70[35].context = v;
        DAT_00bf1b70[35].code = 0x47525354;
        DAT_00bf1b70[35].name = p;
        DAT_00bf1b70[36].context = v;
        DAT_00bf1b70[36].code = 0x52434c4d;
        DAT_00bf1b70[36].name = p;
        DAT_00bf1b70[37].context = v;
        DAT_00bf1b70[37].code = 0x50434e54;
        DAT_00bf1b70[37].name = p;
        DAT_00bf1b70[38].context = v;
        DAT_00bf1b70[38].code = 0x484c5354;
        DAT_00bf1b70[38].name = p;
        DAT_00bf1b70[39].context = v;
        DAT_00bf1b70[39].code = 0x4841434b;
        DAT_00bf1b70[39].name = p;
        DAT_00bf1b70[40].context = v;
        DAT_00bf1b70[40].code = 0x48584652;
        DAT_00bf1b70[40].name = p;
        DAT_00bf1b70[41].context = v;
        DAT_00bf1b70[41].code = 0x4854534e;
        DAT_00bf1b70[41].name = p;
        DAT_00bf1b70[42].context = v;
        DAT_00bf1b70[42].code = 0x48545253;
        DAT_00bf1b70[42].name = p;
        DAT_00bf1b70[43].context = v;
        DAT_00bf1b70[43].code = 0x4854464e;
        DAT_00bf1b70[43].name = p;
        DAT_00bf1b70[44].context = v;
        DAT_00bf1b70[44].code = 0x52535251;
        DAT_00bf1b70[44].name = p;
        DAT_00bf1b70[45].context = v;
        DAT_00bf1b70[45].code = 0x5253434c;
        DAT_00bf1b70[45].name = p;
        DAT_00bf1b70[46].context = v;
        DAT_00bf1b70[46].code = 0x51454e54;
        DAT_00bf1b70[46].name = p;
        DAT_00bf1b70[47].context = v;
        DAT_00bf1b70[47].code = 0x514c5654;
        DAT_00bf1b70[47].name = p;
        DAT_00bf1b70[48].context = v;
        DAT_00bf1b70[48].code = 0x44514547;
        DAT_00bf1b70[48].name = p;
        DAT_00bf1b70[49].context = v;
        DAT_00bf1b70[49].code = 0x514b434b;
        DAT_00bf1b70[49].name = p;
        DAT_00bf1b70[50].context = v;
        DAT_00bf1b70[50].code = 0x55515545;
        DAT_00bf1b70[50].name = p;
        DAT_00c1da04 = 1;
    }
}

// FUNCTION: 0x00425230
void __stdcall FUN_00425230(Fesl::FeslUnknown_0041F960 *fields, int value)
{
    fields->SetUnk24(value);
}

// FUNCTION: 0x00425240
unsigned __stdcall FUN_00425240(const Fesl::FeslUnknown_0041F960 *fields)
{
    return fields->GetFlags() & 0x00ffffff;
}

// FUNCTION: 0x00425250
int __stdcall FUN_00425250(Fesl::FeslUnknown_0041F960 *fields)
{
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40(DAT_00BF1484));
    if (value)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// FUNCTION: 0x00425280
bool __stdcall FUN_00425280(Fesl::FeslUnknown_0041F960 *fields, unsigned char *out, int size)
{
    unsigned char *value = fields->FUN_0041FC40(PTR_s_localizedMessage_00bf1488);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, size, reinterpret_cast<unsigned char *>(&DAT_00adff52));
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x00425420
unsigned int __stdcall FUN_00425420(const Fesl::FeslUnknown_0041F960 *fields, char flagA, char flagB)
{
    unsigned int v = (fields->GetUnk24() & 0xffffff) | 0x80000000;
    if (flagB != 0)
    {
        v |= 0x30000000;
    }
    if (flagA != 0)
    {
        v |= 0x40000000;
    }
    return v;
}

// FUNCTION: 0x00425490
int __stdcall FUN_00425490(const Fesl::FeslUnknown_0041F960 *fields)
{
    const Fesl::FeslUnknown_0041CBB0 *parameters =
        static_cast<const Fesl::FeslUnknown_0041CBB0 *>(DAT_00C1DA08->GetFrameworkParameters());
    unsigned length = fields->GetLength();
    return parameters->GetPacketFragmentationSize() < length;
}

unsigned char DAT_00c1da04;
int DAT_00bf13a8 = 11406484;
const char *DAT_00BF1484 = "errorCode";
const char *PTR_s_localizedMessage_00bf1488 = "localizedMessage";
