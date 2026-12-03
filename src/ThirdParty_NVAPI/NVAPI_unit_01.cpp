#include <windows.h>

// NVIDIA's NVAPI static library as the executable carries it: nvapi.dll is loaded on demand and every exported
// entry point is reached through a slot of this table, filled from nvapi_QueryInterface by the interface ids.
struct NvapiState
{
    int initialized;
    int status;
    int noImplementationStatus;
};

struct NvapiSlot
{
    void *function;
    unsigned int id;
};

extern NvapiState DAT_00C1C11C;
extern NvapiSlot DAT_00C1C128[];

// FUNCTION: 0x00A1E704
int __cdecl NvAPI_NoImplementationStub()
{
    return DAT_00C1C11C.noImplementationStatus;
}

// NONMATCHING: 134 bytes differ; the exe routine is hand-written assembly (pushad/popad around the body, esi/ebp for the module and the query function, no stack frame)
// FUNCTION: 0x00A1E70A
int __cdecl NvAPI_Initialize()
{
    if (DAT_00C1C11C.initialized)
        return 0;
    HMODULE module = LoadLibraryA("nvapi.dll");
    DAT_00C1C11C.status = -2;
    if (module)
    {
        typedef void *(__cdecl * QueryInterface)(unsigned int id);
        QueryInterface query = (QueryInterface)GetProcAddress(module, "nvapi_QueryInterface");
        bool ok = false;
        if (query)
        {
            int(__cdecl * initialize)() = (int(__cdecl *)())query(0x150E828);
            if (initialize && initialize() >= 0)
                ok = true;
        }
        if (ok)
        {
            DAT_00C1C11C.status = 0;
            DAT_00C1C11C.noImplementationStatus = -3;
            for (NvapiSlot *slot = DAT_00C1C128; slot->id; ++slot)
            {
                void *function = query(slot->id);
                if (function)
                    slot->function = function;
            }
        }
        else
        {
            DAT_00C1C11C.status = -1;
        }
    }
    if (DAT_00C1C11C.status == 0)
        DAT_00C1C11C.initialized = 1;
    return DAT_00C1C11C.status;
}

// FUNCTION: 0x00A1E7A4
int __cdecl FUN_00A1E7A4(int status, char *buf)
{
    return ((int(__cdecl *)(int, char *))DAT_00C1C128[0].function)(status, buf);
}

// FUNCTION: 0x00A1E7C2
int __cdecl FUN_00A1E7C2(void *buf, unsigned int *v)
{
    return ((int(__cdecl *)(void *, unsigned int *))DAT_00C1C128[5].function)(buf, v);
}

// FUNCTION: 0x00A1E7C8
int __cdecl FUN_00A1E7C8(void *buf, unsigned int *v)
{
    return ((int(__cdecl *)(void *, unsigned int *))DAT_00C1C128[6].function)(buf, v);
}

// FUNCTION: 0x00A1E86A
int __cdecl FUN_00A1E86A(void *dev, void *s)
{
    return ((int(__cdecl *)(void *, void *))DAT_00C1C128[33].function)(dev, s);
}

// FUNCTION: 0x00A1E870
int __cdecl FUN_00A1E870(void *dev, unsigned int id)
{
    return ((int(__cdecl *)(void *, unsigned int))DAT_00C1C128[34].function)(dev, id);
}

// FUNCTION: 0x00A1E948
int __cdecl FUN_00A1E948(void *dev, int *a, int *b, int *c)
{
    return ((int(__cdecl *)(void *, int *, int *, int *))DAT_00C1C128[70].function)(dev, a, b, c);
}

// Every slot starts at the no-implementation stub; the ids are the library's interface ids, the table ends at id 0.
#define S ((void *)NvAPI_NoImplementationStub)
NvapiState DAT_00C1C11C = {0, 0, -4};
NvapiSlot DAT_00C1C128[214] = {
    {S, 0x6C2D048C}, {S, 0x01053FA5}, {S, 0xF951A4D1}, {S, 0x9ABDD40D},
    {S, 0x20DE9260}, {S, 0xE5AC921F}, {S, 0x48B3EA59}, {S, 0x34EF9506},
    {S, 0x5018ED61}, {S, 0x63F9799E}, {S, 0xEE1370CF}, {S, 0xADD604D1},
    {S, 0xAEA3FA32}, {S, 0x35C29134}, {S, 0x22A78B05}, {S, 0x4888D790},
    {S, 0x2863148D}, {S, 0xAB163097}, {S, 0x67B5DB55}, {S, 0x3092AC32},
    {S, 0xD995937E}, {S, 0xC64FF367}, {S, 0xFA13E65A}, {S, 0x6AE16EC3},
    {S, 0x09734F1D}, {S, 0x69C6F365}, {S, 0x67EFD887}, {S, 0x41511594},
    {S, 0x2DC95125}, {S, 0x4085DE45}, {S, 0x172409B4}, {S, 0x9FB063DF},
    {S, 0x3FC9A59C}, {S, 0x4B708B54}, {S, 0xD44D3C4E}, {S, 0x0F2DD3F2},
    {S, 0x6800F5FC}, {S, 0xC7985ED5}, {S, 0x80C9FD3B}, {S, 0x6D6FDAD4},
    {S, 0x754033F0}, {S, 0xCDE4A28A}, {S, 0x2AB714AB}, {S, 0xDBC803EC},
    {S, 0x12EE68F2}, {S, 0x18CDF365}, {S, 0xD00B8317}, {S, 0x3D7A86BB},
    {S, 0x022CAD61}, {S, 0xB380F218}, {S, 0xFC5A155B}, {S, 0x72B19155},
    {S, 0xD5E13573}, {S, 0x13C7112E}, {S, 0x0F7029C5}, {S, 0x84C9D553},
    {S, 0xB476BF61}, {S, 0x89FFD9A3}, {S, 0x3111BED1}, {S, 0x5CF7F862},
    {S, 0x2BBDA32E}, {S, 0x3D596B93}, {S, 0x7C20C5BE}, {S, 0x905F5C27},
    {S, 0x6317345C}, {S, 0xC182027E}, {S, 0xA4527BF8}, {S, 0xBD4BC56F},
    {S, 0x694BFF4D}, {S, 0xBFDC062C}, {S, 0xDDF5643C}, {S, 0x9D2509EF},
    {S, 0xAEAECD41}, {S, 0x8AAC133D}, {S, 0x73EB9329}, {S, 0xAE9C2019},
    {S, 0xCAC3CE5D}, {S, 0x4EADF5D2}, {S, 0x63E2F56F}, {S, 0x0BE17923},
    {S, 0x86F05D7A}, {S, 0x329D77CD}, {S, 0x4A35DF54}, {S, 0xEB7AF173},
    {S, 0x4E2F76A8}, {S, 0xAE5FBCFE}, {S, 0xB6D62591}, {S, 0x7D554F8E},
    {S, 0x1730BFC9}, {S, 0x0680DE09}, {S, 0xCF8CAF39}, {S, 0x96043CC7},
    {S, 0xBAAABFCC}, {S, 0xE3E89B6F}, {S, 0x37D32E69}, {S, 0xE83D6456},
    {S, 0x40A505E4}, {S, 0xD2277E3A}, {S, 0x36CFF969}, {S, 0x34C9C2D4},
    {S, 0x4ECA2C10}, {S, 0xCEEE8E9F}, {S, 0x2DDFB66E}, {S, 0xC33BAEB1},
    {S, 0x1BB18724}, {S, 0x1BE0B8E5}, {S, 0x2A0A350F}, {S, 0xE4715417},
    {S, 0xACC3DA0A}, {S, 0x2D43FB31}, {S, 0xA561FD7D}, {S, 0x6E042794},
    {S, 0xC74925A0}, {S, 0xD048C3B1}, {S, 0x46FBEB03}, {S, 0x5A04B644},
    {S, 0xE332FA47}, {S, 0x1EA54A3B}, {S, 0x07BCF4AC}, {S, 0xDA141340},
    {S, 0x891FA0AE}, {S, 0x8F6ED0FB}, {S, 0x0518A32C}, {S, 0x987947CD},
    {S, 0xD8C4FE63}, {S, 0xE3640A56}, {S, 0x30C805D5}, {S, 0x5757474A},
    {S, 0xCA36A3AB}, {S, 0x6DFD1C8C}, {S, 0xAED02700}, {S, 0x6BB1EE5D},
    {S, 0x57D9060F}, {S, 0x5DFAB48A}, {S, 0x15658BE6}, {S, 0x25201F3D},
    {S, 0xA81F8992}, {S, 0x8A50F126}, {S, 0x2FDE12C5}, {S, 0xE812EB07},
    {S, 0x283AC65A}, {S, 0x4D7B0709}, {S, 0x76BFA16B}, {S, 0x50016C78},
    {S, 0x53DABBCA}, {S, 0xCDA14D8A}, {S, 0x3805EF7A}, {S, 0x22ED9516},
    {S, 0xB47A657E}, {S, 0xAE921F12}, {S, 0x271EBE10}, {S, 0x1B765642},
    {S, 0xE04F3D86}, {S, 0xDC27D5D4}, {S, 0xAFC4833E}, {S, 0x42892957},
    {S, 0xBF6C1762}, {S, 0x854BA405}, {S, 0xE7CB998D}, {S, 0xA9062C78},
    {S, 0x61D7B624}, {S, 0x4144111A}, {S, 0xF98854C8}, {S, 0x3EFADA1D},
    {S, 0x8E985CCD}, {S, 0xF36A668D}, {S, 0x0F5F4D01}, {S, 0x0957D7B6},
    {S, 0xD6B99D89}, {S, 0x06B89E68}, {S, 0xDBBC0AF4}, {S, 0x66FB7FC0},
    {S, 0xB3BB0772}, {S, 0xFB22D656}, {S, 0xE23B68C1}, {S, 0x1C5659CD},
    {S, 0x054FE75A}, {S, 0x410B5C25}, {S, 0xF60852BD}, {S, 0xD54B8989},
    {S, 0x74073CC9}, {S, 0xBB9EF1C3}, {S, 0xFAB69565}, {S, 0xF5E10439},
    {S, 0xF3B11E68}, {S, 0xF089EEF5}, {S, 0x0A8064F9}, {S, 0xBE7692EC},
    {S, 0xF117B834}, {S, 0x24409F48}, {S, 0x49BCEECF}, {S, 0x239C4545},
    {S, 0x2EC50C2B}, {S, 0x348FF8E1}, {S, 0xAC7E37F4}, {S, 0x3A153134},
    {S, 0xF6A1AD68}, {S, 0x2D68DE96}, {S, 0x1FB0BC30}, {S, 0x451F2134},
    {S, 0x5C069FA3}, {S, 0xDA044458}, {S, 0xC9A8ECEC}, {S, 0x4AB00934},
    {S, 0x3DD6B54B}, {S, 0x4C87E317}, {S, 0xA17DAABE}, {S, 0xE6839B43},
    {S, 0x7BE27FA2}, {S, 0x932CB140}, {S, 0x8B7E99B5}, {S, 0x3CD58F89},
    {S, 0x6E1042B0},
};
#undef S
