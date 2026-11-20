class CEzLcdPage {
public:
    int SetBitmap(int visible, int flags);
};

class CEzLcd {
public:
    char pad0[0x2E4];
    CEzLcdPage* page;
    int SetBitmap(int visible, int flags);
};

// FUNCTION: 0x00897460
int CEzLcd::SetBitmap(int visible, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetBitmap(visible, flags);
}
