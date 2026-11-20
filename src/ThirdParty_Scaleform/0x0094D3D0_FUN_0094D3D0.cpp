// Constructor of the multithreaded load-queue entry: zeroes two words, stores the vftable,
// then the two constructor arguments (second one at +0xC, first one at +0x10).

class GFxLoadQueueEntryMT {
public:
    GFxLoadQueueEntryMT(int a, int b);
    virtual ~GFxLoadQueueEntryMT();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

// FUNCTION: 0x0094D3D0
GFxLoadQueueEntryMT::GFxLoadQueueEntryMT(int a, int b)
{
    unk4 = 0;
    unk8 = 0;
    unkC = b;
    unk10 = a;
}
