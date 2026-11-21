// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <vector>

class CLCDManager {
public:
    virtual ~CLCDManager();

private:
    int pad04[0x6c / 4];
};

class CLCDOutput : public CLCDManager {
public:
    virtual ~CLCDOutput();

protected:
    CLCDManager* m_pActiveScreen;
    std::vector<CLCDManager*> m_LCDMgrList;
};

// Releases the screen list before destroying the LCD manager base.
// FUNCTION: 0x00898F10
CLCDOutput::~CLCDOutput()
{
}
