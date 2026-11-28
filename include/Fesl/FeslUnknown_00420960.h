#pragma once

namespace Fesl
{

// 0x00424FC0 copies these three words into a slot key at +4.
struct FeslUnknown_00420780
{
    const char *name;
    const char *qualifier;
    int id;

    bool FUN_00420780(const FeslUnknown_00420780 &other); // 0x00420780
};

// 0x00420960 and 0x004209A0 walk 32 slots at +0x2E40, with a 0x2C stride.
class FeslUnknown_00420960
{
  public:
    struct Slot
    {
        bool used;
        FeslUnknown_00420780 key;
        int unk10[7];
    };

    Slot *FUN_00420960();                          // 0x00420960
    Slot *FUN_004209A0(FeslUnknown_00420780 *key); // 0x004209A0

    Slot *FUN_00424A80(const char *name); // 0x00424A80
    void FUN_00424FC0(FeslUnknown_00420780 *key, const int *data,
                      int value); // 0x00424FC0

  private:
    char pad00[0x14];
    int count;
    char pad18[0x2E40 - 0x18];
    Slot slots[32];
};

typedef char FeslUnknown_00420960_Slot_size[sizeof(FeslUnknown_00420960::Slot) == 0x2C ? 1 : -1];

} // namespace Fesl
