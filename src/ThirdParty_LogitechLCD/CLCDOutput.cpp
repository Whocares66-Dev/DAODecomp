// FLAGS: /O2 /Ob2 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CLCDOutput.h"
#include "lgLcdOpenContext.h"
#include "lgLcdBitmap160x43x1.h"
#include "lgLcdDeviceDescExW.h"
#include <string.h>

// The constructor writes the last DWORD at +0xcc. CEzLcd embeds the output
// at +0x214 and its next member at +0x2e4.
C_ASSERT(sizeof(CLCDOutput) == 0xd0);

C_ASSERT(sizeof(lgLcdDeviceDescExW) == 0x224);

DWORD WINAPI lgLcdConnectExW(lgLcdConnectContextExW *);

unsigned long __stdcall FUN_00908FF7(int, int, int);

DWORD WINAPI lgLcdEnumerateExW(int connection, int index, lgLcdDeviceDescExW *description);

DWORD WINAPI lgLcdOpen(lgLcdOpenContext *);

DWORD WINAPI lgLcdClose(int);

DWORD WINAPI lgLcdSetAsLCDForegroundApp(int, BOOL);

LONG g_lcdInitRefCount; // the LCD library's initialization count

int FUN_00908F6F();

DWORD WINAPI lgLcdDeInit();

DWORD WINAPI lgLcdDisconnect(int);

DWORD WINAPI lgLcdUpdateBitmap(int device, const lgLcdBitmapHeader *bitmap, DWORD priority);

DWORD WINAPI lgLcdReadSoftButtons(int, DWORD *);

// FUNCTION: 0x00898570
void CLCDOutput::OnLCDButtonDown(int button)
{
    if (m_pActiveScreen)
        m_pActiveScreen->OnLCDButtonDown(button);
}

// FUNCTION: 0x00898590
void CLCDOutput::OnLCDButtonUp(int button)
{
    if (m_pActiveScreen)
        m_pActiveScreen->OnLCDButtonUp(button);
}

// FUNCTION: 0x008985B0
void CLCDOutput::LockScreen(CLCDManager *screen)
{
    if (!m_bLocked)
    {
        m_pActiveScreen = screen;
        m_bLocked = TRUE;
    }
}

// FUNCTION: 0x008985D0
void CLCDOutput::UnlockScreen()
{
    m_bLocked = FALSE;
    m_pActiveScreen = NULL;
}

// Stores the device-family selection and applies it to the connection.
// FUNCTION: 0x008985E0
void CLCDOutput::SetDeviceFamily(int family, int reserved)
{
    m_deviceFamily = family;
    m_reserved = reserved;
    if (m_hConnection == -1)
    {
        if (lgLcdConnectExW(&m_lcdConnectCtx))
            return;
        m_hConnection = m_lcdConnectCtx.connection;
        m_hDevice = -1;
    }
    if (m_hDevice != -1)
    {
        lgLcdClose(m_hDevice);
        m_hDevice = -1;
    }
    FUN_00908FF7(m_hConnection, m_deviceFamily, m_reserved);
}

// FUNCTION: 0x00898660
void CLCDOutput::HandleErrorFromAPI(DWORD error)
{
    switch (error)
    {
    case ERROR_SUCCESS:
        break;
    case ERROR_DEVICE_NOT_CONNECTED:
        OnClosingDevice(m_hDevice);
        break;
    default:
        OnClosingDevice(m_hDevice);
        OnDisconnecting(m_hConnection);
    }
}

// FUNCTION: 0x008986A0
void CLCDOutput::OnScreenExpired(CLCDManager *)
{
    UnlockScreen();
}

// FUNCTION: 0x008986B0
void CLCDOutput::OnDisconnecting(int)
{
    if (m_hConnection != -1)
    {
        lgLcdDisconnect(m_hConnection);
        m_hConnection = -1;
    }
}

// FUNCTION: 0x008986E0
BOOL CLCDOutput::IsOpened()
{
    return m_hDevice != -1;
}

// FUNCTION: 0x008986F0
void CLCDOutput::SetAsForeground(BOOL foreground)
{
    m_bSetAsForeground = foreground;
    if (m_hDevice != -1)
        lgLcdSetAsLCDForegroundApp(m_hDevice, foreground);
}

// Referenced by the EZ LCD wrapper library; the address library has no address for it.
void CLCDOutput::SetScreenPriority(DWORD priority)
{
    m_nPriority = priority;
}

// FUNCTION: 0x00898710
void CLCDOutput::Shutdown()
{
    OnClosingDevice(m_hDevice);
    OnDisconnecting(m_hConnection);
    if (InterlockedDecrement(&g_lcdInitRefCount) == 0)
        lgLcdDeInit();
}

inline void CLCDOutput::HandleButtonState(DWORD state, DWORD button)
{
    if ((m_dwButtonState & button) && !(state & button))
        OnLCDButtonUp(button);
    if (!(m_dwButtonState & button) && (state & button))
        OnLCDButtonDown(button);
}

// FUNCTION: 0x00898750
void CLCDOutput::ReadButtons()
{
    if (IsOpened())
    {
        DWORD state = 0;
        DWORD error = lgLcdReadSoftButtons(m_hDevice, &state);
        if (error != ERROR_SUCCESS)
            HandleErrorFromAPI(error);
        if (m_dwButtonState == state)
            return;
        HandleButtonState(state, 1);
        HandleButtonState(state, 2);
        HandleButtonState(state, 4);
        HandleButtonState(state, 8);
        m_dwButtonState = state;
    }
}

// Tests a device family, then restores the saved family selection.
// FUNCTION: 0x008988A0
BOOL CLCDOutput::IsDeviceFamilySupported(int family, int reserved)
{
    if (m_hConnection == -1)
    {
        if (lgLcdConnectExW(&m_lcdConnectCtx))
            return FALSE;
        m_hConnection = m_lcdConnectCtx.connection;
        m_hDevice = -1;
    }
    FUN_00908FF7(m_hConnection, family, reserved);
    lgLcdDeviceDescExW description;
    memset(&description, 0, sizeof(description));
    DWORD result = lgLcdEnumerateExW(m_hConnection, 0, &description);
    if (result != ERROR_SUCCESS)
    {
        if (result != ERROR_NO_MORE_ITEMS)
        {
            OnClosingDevice(m_hDevice);
            OnDisconnecting(m_hConnection);
            return FALSE;
        }
        FUN_00908FF7(m_hConnection, m_deviceFamily, m_reserved);
        return FALSE;
    }
    FUN_00908FF7(m_hConnection, m_deviceFamily, m_reserved);
    return TRUE;
}

// FUNCTION: 0x008989F0
void CLCDOutput::EnumerateDevices()
{
    if (m_hConnection == -1)
    {
        if (lgLcdConnectExW(&m_lcdConnectCtx))
            return;
        m_hConnection = m_lcdConnectCtx.connection;
        m_hDevice = -1;
    }
    if (m_hDevice != -1)
    {
        lgLcdClose(m_hDevice);
        m_hDevice = -1;
    }

    FUN_00908FF7(m_hConnection, m_deviceFamily, m_reserved);
    lgLcdDeviceDescExW description;
    memset(&description, 0, sizeof(description));
    DWORD result = lgLcdEnumerateExW(m_hConnection, 0, &description);
    if (result != ERROR_SUCCESS)
    {
        if (result != ERROR_NO_MORE_ITEMS)
        {
            OnClosingDevice(m_hDevice);
            OnDisconnecting(m_hConnection);
        }
        return;
    }

    lgLcdOpenContext open;
    memset(&open, 0, sizeof(open));
    open.connection = m_hConnection;
    open.index = 0;
    if (lgLcdOpen(&open) == ERROR_SUCCESS)
    {
        m_hDevice = open.device;
        m_dwButtonState = 0;
        SetAsForeground(m_bSetAsForeground);
    }
}

// FUNCTION: 0x00898B60
void CLCDOutput::OnClosingDevice(int)
{
    if (IsOpened())
    {
        lgLcdClose(m_hDevice);
        m_hDevice = -1;
    }
}

// FUNCTION: 0x00898B90 std::allocator<CLCDManager *>::allocate

// FUNCTION: 0x00898BE0
HRESULT CLCDOutput::Draw()
{
    DWORD priority;
    if (m_pActiveScreen)
    {
        m_pActiveScreen->Draw();
        priority = m_nPriority;
    }
    else
    {
        priority = 0;
    }
    lgLcdBitmap160x43x1 *bitmap = m_pActiveScreen ? m_pActiveScreen->GetLCDScreen() : CLCDManager::GetLCDScreen();
    if (bitmap && m_hDevice != -1 && priority != 0)
    {
        HandleErrorFromAPI(lgLcdUpdateBitmap(m_hDevice, &bitmap->hdr, priority));
        ReadButtons();
    }
    return S_OK;
}

// FUNCTION: 0x00898C40
HRESULT CLCDOutput::Initialize(lgLcdConnectContextW *context, BOOL)
{
    CLCDManager::Initialize();
    for (std::vector<CLCDManager *>::iterator it = m_LCDMgrList.begin(); it != m_LCDMgrList.end(); ++it)
        (*it)->Initialize();

    if (InterlockedIncrement(&g_lcdInitRefCount) == 1 && FUN_00908F6F())
    {
        InterlockedDecrement(&g_lcdInitRefCount);
        return E_FAIL;
    }
    m_lcdConnectCtx.appFriendlyName = L"My App";
    m_lcdConnectCtx.isPersistent = FALSE;
    m_lcdConnectCtx.isAutostartable = FALSE;
    m_lcdConnectCtx.connection = -1;
    m_lcdConnectCtx.dwAppletCapabilitiesSupported = 0;
    m_lcdConnectCtx.dwReserved1 = 0;
    m_lcdConnectCtx.onNotify.notificationCallback = NULL;
    m_lcdConnectCtx.onNotify.notifyContext = NULL;
    if (context)
    {
        m_lcdConnectCtx.appFriendlyName = context->appFriendlyName;
        m_lcdConnectCtx.isPersistent = context->isPersistent;
        m_lcdConnectCtx.isAutostartable = context->isAutostartable;
        m_lcdConnectCtx.onConfigure.configCallback = context->onConfigure.configCallback;
        m_lcdConnectCtx.onConfigure.configContext = context->onConfigure.configContext;
        m_lcdConnectCtx.connection = context->connection;
    }
    return S_OK;
}

// FUNCTION: 0x00898D50
HRESULT CLCDOutput::Initialize(const lgLcdConnectContextExW *context, BOOL)
{
    CLCDManager::Initialize();
    for (std::vector<CLCDManager *>::iterator it = m_LCDMgrList.begin(); it != m_LCDMgrList.end(); ++it)
        (*it)->Initialize();

    if (InterlockedIncrement(&g_lcdInitRefCount) == 1 && FUN_00908F6F())
    {
        InterlockedDecrement(&g_lcdInitRefCount);
        return E_FAIL;
    }
    m_lcdConnectCtx.appFriendlyName = L"My App";
    m_lcdConnectCtx.isPersistent = FALSE;
    m_lcdConnectCtx.isAutostartable = FALSE;
    m_lcdConnectCtx.connection = -1;
    if (context)
        m_lcdConnectCtx = *context;
    return S_OK;
}

// FUNCTION: 0x00898E20
void CLCDOutput::Update(DWORD timestamp)
{
    if (m_pActiveScreen)
        m_pActiveScreen->Update(timestamp);
    if (m_pActiveScreen && m_pActiveScreen->HasExpired())
    {
        m_pActiveScreen = NULL;
        OnScreenExpired(m_pActiveScreen);
        for (std::vector<CLCDManager *>::iterator it = m_LCDMgrList.begin(); it != m_LCDMgrList.end(); ++it)
        {
            CLCDManager *screen = *it;
            if (!screen->HasExpired())
            {
                if (!m_bLocked)
                    m_pActiveScreen = screen;
                break;
            }
        }
        if (!m_pActiveScreen && m_hDevice != -1)
            lgLcdUpdateBitmap(m_hDevice, &CLCDManager::GetLCDScreen()->hdr, 0);
    }
    if (m_hDevice == -1)
        EnumerateDevices();
}

// FUNCTION: 0x00898F10
CLCDOutput::~CLCDOutput()
{
}

// FUNCTION: 0x00898F90
HRESULT CLCDOutput::Initialize()
{
    return Initialize(static_cast<lgLcdConnectContextW *>(NULL), FALSE);
}

// FUNCTION: 0x00898FA0 CLCDOutput::`scalar deleting destructor'

// FUNCTION: 0x00899030 std::vector<CLCDManager *>::_Insert_n

// FUNCTION: 0x00899280 std::vector<CLCDManager *>::insert

// FUNCTION: 0x00899310
CLCDOutput::CLCDOutput()
{
    m_pActiveScreen = NULL;
    m_bLocked = FALSE;
    m_hDevice = -1;
    m_hConnection = -1;
    m_nPriority = 128;
    memset(&m_lcdConnectCtx, 0, sizeof(m_lcdConnectCtx));
    m_bDisplayLocked = FALSE;
    m_bSetAsForeground = FALSE;
    m_deviceFamily = 7;
    m_reserved = 0;
}

// FUNCTION: 0x008993F0 std::vector<CLCDManager *>::push_back

// FUNCTION: 0x00899460
void CLCDOutput::AddScreen(CLCDManager *screen)
{
    m_LCDMgrList.push_back(screen);
}
