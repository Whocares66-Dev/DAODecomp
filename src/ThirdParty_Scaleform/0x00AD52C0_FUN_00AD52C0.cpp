class GAcquireInterface
{
public:
    static int vftable;
};
extern int DAT_00C1D3DC;

// FUNCTION: 0x00AD52C0
void FUN_00AD52C0()
{
    DAT_00C1D3DC = (int)&GAcquireInterface::vftable;
}
