// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy- /GF /MT /GR
#include <windows.h>
#include "NVAPI_unit_01.h"

// NVIDIA's NVAPI static library as the executable carries it: nvapi.dll is loaded on demand and every exported
// entry point is reached through a slot of this table, filled from nvapi_QueryInterface by the interface ids.
struct NvapiState
{
    int initialized;
    int status;
    int noImplementationStatus;
};

// An entry point of any signature: each slot holds the nvapi.dll function for its interface id, called with that
// function's own arguments (the caller cleans the stack).
typedef int(__cdecl *NvapiStubFn)(...);

struct NvapiSlot
{
    NvapiStubFn function;
    unsigned int id;
};

extern NvapiState g_nvapiState;
extern NvapiSlot g_nvapiSlots[];

// FUNCTION: 0x00A1E704
int __cdecl NvAPI_NoImplementationStub(...)
{
    return g_nvapiState.noImplementationStatus;
}

// NONMATCHING: 103 bytes differ; exact size (154 B), the exe routine is hand-written assembly (pushad/popad around the body, esi/ebp for the module and the query function, no stack frame)
// FUNCTION: 0x00A1E70A
int __cdecl NvAPI_Initialize()
{
    if (g_nvapiState.initialized)
        return 0;
    HMODULE module = LoadLibraryA("nvapi.dll");
    int initStatus = 0;
    g_nvapiState.status = -2;
    if (module)
    {
        typedef NvapiStubFn(__cdecl * QueryInterface)(unsigned int id);
        QueryInterface query = reinterpret_cast<QueryInterface>(GetProcAddress(module, "nvapi_QueryInterface"));

        NvapiStubFn initialize = 0;
        if (query)
            initialize = query(0x150E828);
        if (!initialize || initialize() < 0)
            initStatus = -1;

        g_nvapiState.status = initStatus;
        if (initStatus == 0)
        {
            g_nvapiState.noImplementationStatus = -3;
            NvapiSlot *slot = g_nvapiSlots;
            while (unsigned int id = slot->id)
            {
                NvapiStubFn function = query(id);
                if (function)
                    slot->function = function;
                ++slot;
            }
        }
    }

    const int status = g_nvapiState.status;
    if (status == 0)
        g_nvapiState.initialized = 1;
    return status;
}

// All 213 6-byte indirect jump stubs (`jmp dword ptr [g_nvapiSlots[n].function]`) in nvapi.lib's single .text section.
#define NVAPI_STUB(n)                                                                                                  \
    int __cdecl NvAPI_Stub_##n()                                                                                       \
    {                                                                                                                  \
        return g_nvapiSlots[n].function();                                                                             \
    }

// FUNCTION: 0x00A1E7A4
int __cdecl NvAPI_GetErrorMessage(int status, char *buf)
{
    return g_nvapiSlots[0].function(status, buf);
}

NVAPI_STUB(1)
NVAPI_STUB(2)
NVAPI_STUB(3)
NVAPI_STUB(4)

// FUNCTION: 0x00A1E7C2
int __cdecl NvAPI_EnumPhysicalGPUs(void *buf, unsigned int *v)
{
    return g_nvapiSlots[5].function(buf, v);
}

// FUNCTION: 0x00A1E7C8
int __cdecl NvAPI_EnumLogicalGPUs(void *buf, unsigned int *v)
{
    return g_nvapiSlots[6].function(buf, v);
}

NVAPI_STUB(7)
NVAPI_STUB(8)
NVAPI_STUB(9)
NVAPI_STUB(10)
NVAPI_STUB(11)
NVAPI_STUB(12)
NVAPI_STUB(13)
NVAPI_STUB(14)
NVAPI_STUB(15)
NVAPI_STUB(16)
NVAPI_STUB(17)
NVAPI_STUB(18)
NVAPI_STUB(19)
NVAPI_STUB(20)
NVAPI_STUB(21)
NVAPI_STUB(22)
NVAPI_STUB(23)
NVAPI_STUB(24)
NVAPI_STUB(25)
NVAPI_STUB(26)
NVAPI_STUB(27)
NVAPI_STUB(28)
NVAPI_STUB(29)
NVAPI_STUB(30)
NVAPI_STUB(31)
NVAPI_STUB(32)

// FUNCTION: 0x00A1E86A
int __cdecl NvAPI_D3D_GetCurrentSLIState(void *dev, void *s)
{
    return g_nvapiSlots[33].function(dev, s);
}

// FUNCTION: 0x00A1E870
int __cdecl NvAPI_D3D_RegisterApp(void *dev, unsigned int id)
{
    return g_nvapiSlots[34].function(dev, id);
}

NVAPI_STUB(35)
NVAPI_STUB(36)
NVAPI_STUB(37)
NVAPI_STUB(38)
NVAPI_STUB(39)
NVAPI_STUB(40)
NVAPI_STUB(41)
NVAPI_STUB(42)
NVAPI_STUB(43)
NVAPI_STUB(44)
NVAPI_STUB(45)
NVAPI_STUB(46)
NVAPI_STUB(47)
NVAPI_STUB(48)
NVAPI_STUB(49)
NVAPI_STUB(50)
NVAPI_STUB(51)
NVAPI_STUB(52)
NVAPI_STUB(53)
NVAPI_STUB(54)
NVAPI_STUB(55)
NVAPI_STUB(56)
NVAPI_STUB(57)
NVAPI_STUB(58)
NVAPI_STUB(59)
NVAPI_STUB(60)
NVAPI_STUB(61)
NVAPI_STUB(62)
NVAPI_STUB(63)
NVAPI_STUB(64)
NVAPI_STUB(65)
NVAPI_STUB(66)
NVAPI_STUB(67)
NVAPI_STUB(68)
NVAPI_STUB(69)

// FUNCTION: 0x00A1E948
int __cdecl NvAPI_D3D9_QueryAAOverrideMode(void *dev, int *a, int *b, int *c)
{
    return g_nvapiSlots[70].function(dev, a, b, c);
}

NVAPI_STUB(71)
NVAPI_STUB(72)
NVAPI_STUB(73)
NVAPI_STUB(74)
NVAPI_STUB(75)
NVAPI_STUB(76)
NVAPI_STUB(77)
NVAPI_STUB(78)
NVAPI_STUB(79)
NVAPI_STUB(80)
NVAPI_STUB(81)
NVAPI_STUB(82)
NVAPI_STUB(83)
NVAPI_STUB(84)
NVAPI_STUB(85)
NVAPI_STUB(86)
NVAPI_STUB(87)
NVAPI_STUB(88)
NVAPI_STUB(89)
NVAPI_STUB(90)
NVAPI_STUB(91)
NVAPI_STUB(92)
NVAPI_STUB(93)
NVAPI_STUB(94)
NVAPI_STUB(95)
NVAPI_STUB(96)
NVAPI_STUB(97)
NVAPI_STUB(98)
NVAPI_STUB(99)
NVAPI_STUB(100)
NVAPI_STUB(101)
NVAPI_STUB(102)
NVAPI_STUB(103)
NVAPI_STUB(104)
NVAPI_STUB(105)
NVAPI_STUB(106)
NVAPI_STUB(107)
NVAPI_STUB(108)
NVAPI_STUB(109)
NVAPI_STUB(110)
NVAPI_STUB(111)
NVAPI_STUB(112)
NVAPI_STUB(113)
NVAPI_STUB(114)
NVAPI_STUB(115)
NVAPI_STUB(116)
NVAPI_STUB(117)
NVAPI_STUB(118)
NVAPI_STUB(119)
NVAPI_STUB(120)
NVAPI_STUB(121)
NVAPI_STUB(122)
NVAPI_STUB(123)
NVAPI_STUB(124)
NVAPI_STUB(125)
NVAPI_STUB(126)
NVAPI_STUB(127)
NVAPI_STUB(128)
NVAPI_STUB(129)
NVAPI_STUB(130)
NVAPI_STUB(131)
NVAPI_STUB(132)
NVAPI_STUB(133)
NVAPI_STUB(134)
NVAPI_STUB(135)
NVAPI_STUB(136)
NVAPI_STUB(137)
NVAPI_STUB(138)
NVAPI_STUB(139)
NVAPI_STUB(140)
NVAPI_STUB(141)
NVAPI_STUB(142)
NVAPI_STUB(143)
NVAPI_STUB(144)
NVAPI_STUB(145)
NVAPI_STUB(146)
NVAPI_STUB(147)
NVAPI_STUB(148)
NVAPI_STUB(149)
NVAPI_STUB(150)
NVAPI_STUB(151)
NVAPI_STUB(152)
NVAPI_STUB(153)
NVAPI_STUB(154)
NVAPI_STUB(155)
NVAPI_STUB(156)
NVAPI_STUB(157)
NVAPI_STUB(158)
NVAPI_STUB(159)
NVAPI_STUB(160)
NVAPI_STUB(161)
NVAPI_STUB(162)
NVAPI_STUB(163)
NVAPI_STUB(164)
NVAPI_STUB(165)
NVAPI_STUB(166)
NVAPI_STUB(167)
NVAPI_STUB(168)
NVAPI_STUB(169)
NVAPI_STUB(170)
NVAPI_STUB(171)
NVAPI_STUB(172)
NVAPI_STUB(173)
NVAPI_STUB(174)
NVAPI_STUB(175)
NVAPI_STUB(176)
NVAPI_STUB(177)
NVAPI_STUB(178)
NVAPI_STUB(179)
NVAPI_STUB(180)
NVAPI_STUB(181)
NVAPI_STUB(182)
NVAPI_STUB(183)
NVAPI_STUB(184)
NVAPI_STUB(185)
NVAPI_STUB(186)
NVAPI_STUB(187)
NVAPI_STUB(188)
NVAPI_STUB(189)
NVAPI_STUB(190)
NVAPI_STUB(191)
NVAPI_STUB(192)
NVAPI_STUB(193)
NVAPI_STUB(194)
NVAPI_STUB(195)
NVAPI_STUB(196)
NVAPI_STUB(197)
NVAPI_STUB(198)
NVAPI_STUB(199)
NVAPI_STUB(200)
NVAPI_STUB(201)
NVAPI_STUB(202)
NVAPI_STUB(203)
NVAPI_STUB(204)
NVAPI_STUB(205)
NVAPI_STUB(206)
NVAPI_STUB(207)
NVAPI_STUB(208)
NVAPI_STUB(209)
NVAPI_STUB(210)
NVAPI_STUB(211)
NVAPI_STUB(212)

#undef NVAPI_STUB

// Every slot starts at the no-implementation stub; the ids are the library's interface ids, the table ends at id 0.
#define S NvAPI_NoImplementationStub
NvapiState g_nvapiState = {0, 0, -4};
NvapiSlot g_nvapiSlots[214] = {
    {S, 0x6C2D048C}, {S, 0x01053FA5}, {S, 0xF951A4D1}, {S, 0x9ABDD40D}, {S, 0x20DE9260}, {S, 0xE5AC921F},
    {S, 0x48B3EA59}, {S, 0x34EF9506}, {S, 0x5018ED61}, {S, 0x63F9799E}, {S, 0xEE1370CF}, {S, 0xADD604D1},
    {S, 0xAEA3FA32}, {S, 0x35C29134}, {S, 0x22A78B05}, {S, 0x4888D790}, {S, 0x2863148D}, {S, 0xAB163097},
    {S, 0x67B5DB55}, {S, 0x3092AC32}, {S, 0xD995937E}, {S, 0xC64FF367}, {S, 0xFA13E65A}, {S, 0x6AE16EC3},
    {S, 0x09734F1D}, {S, 0x69C6F365}, {S, 0x67EFD887}, {S, 0x41511594}, {S, 0x2DC95125}, {S, 0x4085DE45},
    {S, 0x172409B4}, {S, 0x9FB063DF}, {S, 0x3FC9A59C}, {S, 0x4B708B54}, {S, 0xD44D3C4E}, {S, 0x0F2DD3F2},
    {S, 0x6800F5FC}, {S, 0xC7985ED5}, {S, 0x80C9FD3B}, {S, 0x6D6FDAD4}, {S, 0x754033F0}, {S, 0xCDE4A28A},
    {S, 0x2AB714AB}, {S, 0xDBC803EC}, {S, 0x12EE68F2}, {S, 0x18CDF365}, {S, 0xD00B8317}, {S, 0x3D7A86BB},
    {S, 0x022CAD61}, {S, 0xB380F218}, {S, 0xFC5A155B}, {S, 0x72B19155}, {S, 0xD5E13573}, {S, 0x13C7112E},
    {S, 0x0F7029C5}, {S, 0x84C9D553}, {S, 0xB476BF61}, {S, 0x89FFD9A3}, {S, 0x3111BED1}, {S, 0x5CF7F862},
    {S, 0x2BBDA32E}, {S, 0x3D596B93}, {S, 0x7C20C5BE}, {S, 0x905F5C27}, {S, 0x6317345C}, {S, 0xC182027E},
    {S, 0xA4527BF8}, {S, 0xBD4BC56F}, {S, 0x694BFF4D}, {S, 0xBFDC062C}, {S, 0xDDF5643C}, {S, 0x9D2509EF},
    {S, 0xAEAECD41}, {S, 0x8AAC133D}, {S, 0x73EB9329}, {S, 0xAE9C2019}, {S, 0xCAC3CE5D}, {S, 0x4EADF5D2},
    {S, 0x63E2F56F}, {S, 0x0BE17923}, {S, 0x86F05D7A}, {S, 0x329D77CD}, {S, 0x4A35DF54}, {S, 0xEB7AF173},
    {S, 0x4E2F76A8}, {S, 0xAE5FBCFE}, {S, 0xB6D62591}, {S, 0x7D554F8E}, {S, 0x1730BFC9}, {S, 0x0680DE09},
    {S, 0xCF8CAF39}, {S, 0x96043CC7}, {S, 0xBAAABFCC}, {S, 0xE3E89B6F}, {S, 0x37D32E69}, {S, 0xE83D6456},
    {S, 0x40A505E4}, {S, 0xD2277E3A}, {S, 0x36CFF969}, {S, 0x34C9C2D4}, {S, 0x4ECA2C10}, {S, 0xCEEE8E9F},
    {S, 0x2DDFB66E}, {S, 0xC33BAEB1}, {S, 0x1BB18724}, {S, 0x1BE0B8E5}, {S, 0x2A0A350F}, {S, 0xE4715417},
    {S, 0xACC3DA0A}, {S, 0x2D43FB31}, {S, 0xA561FD7D}, {S, 0x6E042794}, {S, 0xC74925A0}, {S, 0xD048C3B1},
    {S, 0x46FBEB03}, {S, 0x5A04B644}, {S, 0xE332FA47}, {S, 0x1EA54A3B}, {S, 0x07BCF4AC}, {S, 0xDA141340},
    {S, 0x891FA0AE}, {S, 0x8F6ED0FB}, {S, 0x0518A32C}, {S, 0x987947CD}, {S, 0xD8C4FE63}, {S, 0xE3640A56},
    {S, 0x30C805D5}, {S, 0x5757474A}, {S, 0xCA36A3AB}, {S, 0x6DFD1C8C}, {S, 0xAED02700}, {S, 0x6BB1EE5D},
    {S, 0x57D9060F}, {S, 0x5DFAB48A}, {S, 0x15658BE6}, {S, 0x25201F3D}, {S, 0xA81F8992}, {S, 0x8A50F126},
    {S, 0x2FDE12C5}, {S, 0xE812EB07}, {S, 0x283AC65A}, {S, 0x4D7B0709}, {S, 0x76BFA16B}, {S, 0x50016C78},
    {S, 0x53DABBCA}, {S, 0xCDA14D8A}, {S, 0x3805EF7A}, {S, 0x22ED9516}, {S, 0xB47A657E}, {S, 0xAE921F12},
    {S, 0x271EBE10}, {S, 0x1B765642}, {S, 0xE04F3D86}, {S, 0xDC27D5D4}, {S, 0xAFC4833E}, {S, 0x42892957},
    {S, 0xBF6C1762}, {S, 0x854BA405}, {S, 0xE7CB998D}, {S, 0xA9062C78}, {S, 0x61D7B624}, {S, 0x4144111A},
    {S, 0xF98854C8}, {S, 0x3EFADA1D}, {S, 0x8E985CCD}, {S, 0xF36A668D}, {S, 0x0F5F4D01}, {S, 0x0957D7B6},
    {S, 0xD6B99D89}, {S, 0x06B89E68}, {S, 0xDBBC0AF4}, {S, 0x66FB7FC0}, {S, 0xB3BB0772}, {S, 0xFB22D656},
    {S, 0xE23B68C1}, {S, 0x1C5659CD}, {S, 0x054FE75A}, {S, 0x410B5C25}, {S, 0xF60852BD}, {S, 0xD54B8989},
    {S, 0x74073CC9}, {S, 0xBB9EF1C3}, {S, 0xFAB69565}, {S, 0xF5E10439}, {S, 0xF3B11E68}, {S, 0xF089EEF5},
    {S, 0x0A8064F9}, {S, 0xBE7692EC}, {S, 0xF117B834}, {S, 0x24409F48}, {S, 0x49BCEECF}, {S, 0x239C4545},
    {S, 0x2EC50C2B}, {S, 0x348FF8E1}, {S, 0xAC7E37F4}, {S, 0x3A153134}, {S, 0xF6A1AD68}, {S, 0x2D68DE96},
    {S, 0x1FB0BC30}, {S, 0x451F2134}, {S, 0x5C069FA3}, {S, 0xDA044458}, {S, 0xC9A8ECEC}, {S, 0x4AB00934},
    {S, 0x3DD6B54B}, {S, 0x4C87E317}, {S, 0xA17DAABE}, {S, 0xE6839B43}, {S, 0x7BE27FA2}, {S, 0x932CB140},
    {S, 0x8B7E99B5}, {S, 0x3CD58F89}, {S, 0x6E1042B0},
};
#undef S
