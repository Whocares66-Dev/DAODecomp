class GWaitable {
public:
    void CallWaitHandlers();
};

// FUNCTION: 0x004176A0
void FUN_004176A0(GWaitable* waitable)
{
    waitable->CallWaitHandlers();
}
