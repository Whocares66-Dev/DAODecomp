class CEzLcdPage {
public:
    int SetOrigin(int x, int y, int flags);
};

class CEzLcd {
public:
    char pad0[0x2E4];
    CEzLcdPage* page;
    int SetOrigin(int x, int y, int flags);
};

// FUNCTION: 0x00897480
int CEzLcd::SetOrigin(int x, int y, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetOrigin(x, y, flags);
}
