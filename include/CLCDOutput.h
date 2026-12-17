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
    HRESULT Initialize(lgLcdConnectContextW *context, BOOL useWindow);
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

    CLCDManager *m_pActiveScreen;            // +0x70
    std::vector<CLCDManager *> m_LCDMgrList; // +0x74
    int m_hConnection;                       // +0x84
    int m_hDevice;                           // +0x88
    DWORD m_nPriority;                       // +0x8C
    BOOL m_bLocked;                          // +0x90
    BOOL m_bDisplayLocked;                   // +0x94
    DWORD m_dwButtonState;                   // +0x98
    BOOL m_bSetAsForeground;                 // +0x9C
    lgLcdConnectContextExW m_lcdConnectCtx;  // +0xA0 (0x28 bytes)
    int m_deviceFamily;                      // +0xC8
    int m_reserved;                          // +0xCC, the last DWORD the constructor writes; 0xD0 bytes
};
