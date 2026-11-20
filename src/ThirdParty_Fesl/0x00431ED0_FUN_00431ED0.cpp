struct FeslInner {
    virtual void vf0();
    virtual void Notify(int a, int b);
    char pad[0x126];
    bool flag;
};

struct FeslOuter {
    int unk0;
    FeslInner* inner;
    void Run();
};

// Sets a flag on the inner object and calls its virtual slot 1 with (7, 0).
// FUNCTION: 0x00431ED0
void FeslOuter::Run()
{
    inner->flag = true;
    inner->Notify(7, 0);
}
