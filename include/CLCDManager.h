#pragma once

#include "CLCDCollection.h"
#include "CLCDGfx.h"

struct lgLcdBitmap160x43x1;

class CLCDManager : public CLCDCollection
{
  public:
    CLCDManager();
    virtual ~CLCDManager();
    virtual HRESULT Initialize();
    virtual void Shutdown();
    virtual HRESULT Draw();
    virtual void Update(DWORD timestamp);
    virtual void OnLCDButtonDown(int button);
    virtual void OnLCDButtonUp(int button);
    virtual BOOL HasExpired();
    void SetExpiration(DWORD milliseconds);
    lgLcdBitmap160x43x1 *GetLCDScreen();

  private:
    CLCDGfx m_Gfx;
    DWORD m_dwStartTime, m_dwElapsedTime, m_dwExpirationTime;
};
