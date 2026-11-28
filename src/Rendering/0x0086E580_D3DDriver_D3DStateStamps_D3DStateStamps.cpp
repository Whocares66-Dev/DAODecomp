#include <string.h>

void *__cdecl memset(void *dst, int value, size_t count);

namespace D3DDriver
{
class D3DStateStamps
{
  public:
    void Reset();
    int unk0;
    int unk4;
    int pad8[(0x350 - 8) / 4];
    int unk350[0x40 / 4];
    int unk390[0x840 / 4];
    int unkbd0[0x380 / 4];
    int unkf50;
    int unkf54[0x40 / 4];
    int unkf94[0x40 / 4];
    int unkfd4;
};

// FUNCTION: 0x0086E580
void D3DStateStamps::Reset()
{
    unk0 = 0;
    unk4 = 0;
    memset(pad8, 0, 0x348);
    memset(unk350, 0, 0x40);
    memset(unk390, 0, 0x840);
    memset(unkbd0, 0, 0x380);
    unkf50 = 0;
    memset(unkf54, 0, 0x40);
    memset(unkf94, 0, 0x40);
    unkfd4 = 0;
}
} // namespace D3DDriver
