class CEzLcdPage {
public:
    int FUN_008980A0(int, int);
};
class CEzLcd {
public:
    char pad0[0x2E4];
    CEzLcdPage* page;
    int AddBitmap();
};

// FUNCTION: 0x00897720
int CEzLcd::AddBitmap()
{
    if (page == 0)
        return 0;
    return page->FUN_008980A0(0xA0, 0x2B);
}
