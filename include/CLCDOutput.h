#pragma once

#include "CLCDManager.h"
#include "lgLcdConnectContextW.h"
#include "lgLcdConnectContextExW.h"
#include <vector>

class CLCDOutput : public CLCDManager
{
  public:
    CLCDOutput();
    virtual ~CLCDOutput();
    virtual HRESULT Initialize();
    HRESULT Initialize(const lgLcdConnectContextW *context, BOOL useWindow);
    HRESULT Initialize(const lgLcdConnectContextExW *context, BOOL useWindow);
    virtual void Shutdown();
    virtual HRESULT Draw();
    virtual void Update(DWORD timestamp);

    void AddScreen(CLCDManager *screen);
    void LockScreen(CLCDManager *screen);
    void UnlockScreen();
    BOOL IsOpened();
    void SetAsForeground(BOOL foreground);
    void SetScreenPriority(DWORD priority);
    void SetDeviceFamily(int family, int reserved);
    BOOL IsDeviceFamilySupported(int family, int reserved);

  protected:
    virtual void OnLCDButtonDown(int button);
    virtual void OnLCDButtonUp(int button);
    virtual void OnScreenExpired(CLCDManager *screen);
    virtual void OnClosingDevice(int device);
    virtual void OnDisconnecting(int connection);
    void ReadButtons();
    void HandleButtonState(DWORD state, DWORD button);
    void HandleErrorFromAPI(DWORD error);
    void EnumerateDevices();

    CLCDManager *m_pActiveScreen;
    std::vector<CLCDManager *> m_LCDMgrList;
    int m_hConnection;
    int m_hDevice;
    DWORD m_nPriority;
    BOOL m_bLocked;
    BOOL m_bDisplayLocked;
    DWORD m_dwButtonState;
    BOOL m_bSetAsForeground;
    lgLcdConnectContextExW m_lcdConnectCtx;
    int m_deviceFamily;
    int m_reserved;
};
