// Candidate for 0x00A66470 Items::SlotToMask.

namespace Items {
// FUNCTION: 0x00A66470
unsigned int __cdecl SlotToMask(unsigned int slot) {
    if (slot < 0x14) {
        return 1u << slot;
    }
    return 0xff;
}
}
