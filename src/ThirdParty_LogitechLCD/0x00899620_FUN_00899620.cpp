// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <windows.h>
#include <list>

#include "CLCDGfx.h"

class CLCDBase {
public:
    virtual ~CLCDBase();
    virtual HRESULT Initialize();
    virtual void Shutdown();

private:
    int pad4[12];
};

class CLCDCollection : public CLCDBase {
public:
    virtual ~CLCDCollection();

protected:
    std::list<CLCDBase*> m_Objects;
};

class CLCDManager : public CLCDCollection {
public:
    virtual ~CLCDManager();
    virtual HRESULT Initialize();
    virtual void Shutdown();

private:
    CLCDGfx m_Gfx;
    DWORD m_dwStartTime, m_dwElapsedTime, m_dwExpirationTime;
};

__forceinline void CLCDManager::Shutdown() {
    m_Gfx.Shutdown();
}

// Shuts down the screen graphics before destroying the graphics member and collection base.
// FUNCTION: 0x00899620
CLCDManager::~CLCDManager() {
    Shutdown();
}
