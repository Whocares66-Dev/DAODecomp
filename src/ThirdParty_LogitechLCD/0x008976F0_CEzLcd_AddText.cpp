class CEzLcdPage {
public:
    int FUN_00897E10(int p1, int p2, int p3, int p4, int flag);
};

class CEzLcd {
public:
    char pad0[0x2E4];
    CEzLcdPage* page;

    int AddText(int p1, int p2, int p3, int p4);
};

// FUNCTION: 0x008976F0
int CEzLcd::AddText(int p1, int p2, int p3, int p4)
{
    if (page == 0)
        return 0;
    return page->FUN_00897E10(p1, p2, p3, p4, 1);
}
