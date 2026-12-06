#pragma once

namespace Fesl
{

// 0x00424FC0 copies these three words into a slot key at +4.
struct HandlerKey
{
    const char *name;
    const char *qualifier;
    int id;

    HandlerKey()
    {
    }
    explicit HandlerKey(const char *nm) : name(nm), qualifier(0), id(0)
    {
    }
    HandlerKey(const char *nm, const char *qual) : name(nm), qualifier(qual), id(0)
    {
    }

    bool Matches(const HandlerKey &other); // 0x00420780
};

// 0x00420960 and 0x004209A0 walk 32 slots at +0x2E40, with a 0x2C stride.
class TransactorSlots
{
  public:
    struct Slot
    {
        bool used;
        HandlerKey key;
        int unk10[7];
    };

    Slot *FUN_00420960();                // 0x00420960
    Slot *FUN_004209A0(HandlerKey *key); // 0x004209A0

    Slot *FUN_00424A80(const char *name); // 0x00424A80
    void RegisterHandler(HandlerKey *key, const int *data,
                         int value); // 0x00424FC0

  private:
    char pad00[0x14];
    int count;
    char pad18[0x2E40 - 0x18];
    Slot slots[32];
};

typedef char FeslUnknown_00420960_Slot_size[sizeof(TransactorSlots::Slot) == 0x2C ? 1 : -1];

} // namespace Fesl
