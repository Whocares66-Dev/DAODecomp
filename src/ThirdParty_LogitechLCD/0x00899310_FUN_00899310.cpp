// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <stddef.h>
#include <string.h>

class CLCDManager {
public:
    CLCDManager();
    virtual ~CLCDManager();
private:
    int pad04[27];
};

namespace std {
template<class T> class vector {
public:
    __forceinline vector() { _Buy(0); }
    __forceinline bool _Buy(unsigned capacity) {
        first = 0;
        last = 0;
        end = 0;
        if (!capacity)
            return false;
        first = static_cast<T*>(::operator new(capacity * sizeof(T)));
        last = first;
        end = first + capacity;
        return true;
    }
    __forceinline ~vector() { _Tidy(); }
    void _Tidy();

private:
    char allocator;
    T* first;
    T* last;
    T* end;
};
}

struct lgLcdConnectContextEx {
    const wchar_t* appFriendlyName;
    int isPersistent;
    int isAutostartable;
    unsigned long (__stdcall *configCallback)(int, const void*);
    void* configContext;
    int connection;
    unsigned long dwAppletCapabilities;
    unsigned long dwReserved1;
    unsigned long (__stdcall *notificationCallback)(int, const void*, unsigned long,
                                              unsigned long, unsigned long, unsigned long, unsigned long);
    void* notificationContext;
};

class CLCDOutput : public CLCDManager {
public:
    CLCDOutput();
    virtual ~CLCDOutput();

private:
    CLCDManager* m_pActiveScreen;
    std::vector<CLCDManager*> m_LCDMgrList;
    int m_hConnection;
    int m_hDevice;
    unsigned long m_nPriority;
    int m_bLocked;
    int m_bDisplayLocked;
    unsigned long m_dwButtonState;
    int m_bSetAsForeground;
    lgLcdConnectContextEx m_lcdConnectCtx;
    volatile unsigned long unkC8;
    volatile unsigned long unkCC;
};

// Initializes the screen list, device handles, display settings and connection context.
// FUNCTION: 0x00899310
CLCDOutput::CLCDOutput()
{
    m_pActiveScreen = 0;
    m_bLocked = 0;
    m_hDevice = -1;
    m_hConnection = -1;
    m_nPriority = 128;
    memset(&m_lcdConnectCtx, 0, sizeof(m_lcdConnectCtx));
    m_bDisplayLocked = 0;
    m_bSetAsForeground = 0;
    unkC8 = 7;
    unkCC = 0;
}

