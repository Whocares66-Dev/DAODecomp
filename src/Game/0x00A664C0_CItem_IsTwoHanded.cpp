// best attempt, score 4 (0 = match), Claude Sonnet 5.5: IsTwoHanded itself matches byte for byte (0 bytes differ) when Items::SlotToMask is defined noinline in the same file: the compiler then knows SlotToMask does not clobber edx and keeps the first result in edx, with no push/pop. Remaining score 4: the checker compares my SlotToMask body with the original at 0xa66470 and they differ (8 bytes). I tried 1u<<slot (8 bytes differ), 1<<(slot&31) (9), and a slot>=32 guard (14). The real body is unknown; it only has to leave edx untouched. The caller is correct as it is.
namespace Items {
__declspec(noinline) unsigned int __cdecl SlotToMask(unsigned int slot) { return 1u << slot; }
}

class CItem {
public:
    int unk0;
    unsigned int GetEquippableSlots();
    bool IsTwoHanded();
};

// FUNCTION: 0x00A664C0
bool CItem::IsTwoHanded()
{
    return GetEquippableSlots() == Items::SlotToMask(0);
}
