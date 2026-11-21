// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <intrin.h>
#include <list>

class CLCDBase {
public:
    virtual ~CLCDBase();

private:
    char pad04[0x30];
};

typedef std::list<CLCDBase*> LCD_OBJECT_LIST;

class CLCDCollection : public CLCDBase {
public:
    virtual ~CLCDCollection();

protected:
    LCD_OBJECT_LIST m_Objects;
};

class CLCDManager : public CLCDCollection {
public:
    virtual ~CLCDManager();
};

class CEzLcdPage : public CLCDManager {
public:
    virtual ~CEzLcdPage();
};

// Deletes each display object owned by the page.
// FUNCTION: 0x008982C0
CEzLcdPage::~CEzLcdPage() {
    _ReadWriteBarrier();
    LCD_OBJECT_LIST::iterator current = m_Objects.begin();
    while (current != m_Objects.end()) {
        CLCDBase* object = *current;
        delete object;
        ++current;
    }
}

