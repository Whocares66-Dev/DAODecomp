#include "LockerDownloadRequest.h"

// From
// src/Online/0x00491280_LockerDownloadRequest_LockerDownloadRequest_constLockerDownloadRequest.cpp
// FUNCTION: 0x00491280
LockerDownloadRequest::LockerDownloadRequest(const LockerDownloadRequest &other)
    : state(other.state), first(other.first), second(other.second)
{
    unk3C = other.unk3C;
    unk40 = other.unk40;
    flag44 = other.flag44;
}

// From src/Online/0x00491400_LockerDownloadRequest_LockerDownloadRequest.cpp
// FUNCTION: 0x00491400
LockerDownloadRequest::LockerDownloadRequest()
{
    state = -1;
    flag44 = true;
}

// From src/Online/0x00491460_LockerDownloadRequest_LockerDownloadRequest.cpp
// FUNCTION: 0x00491460
LockerDownloadRequest::~LockerDownloadRequest()
{
}

// From src/Online/0x004914C0_LockerManager_AcquireLockerUrl.cpp
#include "ECBase/ECString.h"
class OnlineDownload;
class IC;
class IB;
class IA;

#include "Stub.h"

class Result
{
  public:
    int unk0;
    char text[256];
    Result *FUN_00421E00(OnlineDownload *d);
};

class OnlineFeatures
{
  public:
    ECBase::ECString GetFeslErrorText(int code, int count, void *entries);
};

#include "EclipseGame.h"

class OnlineDownload
{
  public:
    char FUN_0041FCE0();
};

class IC
{
  public:
    virtual void vf00();
    virtual void vf04(OnlineDownload *a, OnlineDownload *b, int c);
};

class IB
{
  public:
    virtual IC *vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(OnlineDownload *d);
};

class IA
{
  public:
    virtual void vf00();
    virtual IB *vf04();
};

IA *FUN_0041E250();
extern char DAT_00AEBE94;

class LockerManager
{
  public:
    int unk0;
    ECBase::ECString wname4;
    char pad[0x2924 - 0x20];
    OnlineDownload *download2924;
    OnlineDownload *download2928;

    bool AcquireLockerUrl();
};

// FUNCTION: 0x004914C0
bool LockerManager::AcquireLockerUrl()
{
    if (FUN_0041E250() != 0)
    {
        if (FUN_0041E250()->vf04() != 0)
        {
            if (FUN_0041E250()->vf04()->vf00() != 0)
            {
                FUN_0041E250()->vf04()->vf2C(download2924);
                IC *u = FUN_0041E250()->vf04()->vf00();
                u->vf04(download2924, download2928, 10000);
                if (download2928->FUN_0041FCE0() == 1 || ((Stub *)download2928)->GetDword_0x20() != 0)
                {
                    ECBase::ECString w130;
                    w130 = EclipseGame::Get()->GetOnlineFeatures()->GetFeslErrorText(
                        ((Stub *)download2928)->GetDword_0x20(), 0, 0);
                    Stub::NoOp(0, &DAT_00AEBE94);
                }
                else
                {
                    Result buf;
                    buf.FUN_00421E00(download2928);
                    wname4 = buf.text;
                    return true;
                }
            }
        }
    }
    return false;
}
