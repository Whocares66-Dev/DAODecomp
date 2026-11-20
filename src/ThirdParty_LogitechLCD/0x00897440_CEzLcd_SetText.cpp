class CEzLcdPage {
public:
    int SetText(int visible, int flags);
};

class CEzLcd {
public:
    char pad0[0x2E4];
    CEzLcdPage* page;
    int SetText(int visible, int flags);
};

// FUNCTION: 0x00897440
int CEzLcd::SetText(int visible, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetText(visible, flags);
}
