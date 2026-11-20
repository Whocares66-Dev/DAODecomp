class CEzLcdPage {
public:
    int SetVisible(int visible, int flags);
};

class CEzLcd {
public:
    char pad0[0x2E4];
    CEzLcdPage* page;
    int SetVisible(int visible, int flags);
};

// FUNCTION: 0x008974A0
int CEzLcd::SetVisible(int visible, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetVisible(visible, flags);
}
