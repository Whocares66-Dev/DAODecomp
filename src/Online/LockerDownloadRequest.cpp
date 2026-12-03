#include "LockerUploadRequest.h"
#include "LockerDownloadRequest.h"
#include "Fesl/TxnPacket.h"
#include "LockerManager.h"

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
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_00421E00.h"

void OnlineDebugOutput(int, const char *);

#include "EclipseGame.h"
#include "OnlineFeatures.h"

class IC
{
  public:
    virtual void vf00();
    virtual void vf04(Fesl::TxnPacket *a, Fesl::TxnPacket *b, int c);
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
    virtual void vf2C(Fesl::TxnPacket *d);
};

ServiceHubImpl *FUN_0041E250();

// FUNCTION: 0x004914C0
bool LockerManager::AcquireLockerUrl()
{
    if (FUN_0041E250() != 0)
    {
        if (FUN_0041E250()->GetService0() != 0)
        {
            if (static_cast<IB *>(FUN_0041E250()->GetService0())->vf00() != 0)
            {
                static_cast<IB *>(FUN_0041E250()->GetService0())->vf2C(download2924);
                IC *u = static_cast<IB *>(FUN_0041E250()->GetService0())->vf00();
                u->vf04(download2924, download2928, 10000);
                if (download2928->HasError() == 1 || download2928->GetStatus() != 0)
                {
                    ECBase::ECString w130;
                    w130 = EclipseGame::Get()->GetOnlineFeatures()->GetFeslErrorText(download2928->GetStatus(), 0, 0);
                    OnlineDebugOutput(0, "GetStats() Failed to obtain Locker URL!\n");
                }
                else
                {
                    Fesl::TagBufferReader buf;
                    buf.FUN_00421E00(download2928);
                    wname4 = buf.GetValue();
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x00491A90 std::vector<LockerUploadRequest>::size
template std::vector<LockerUploadRequest>::size_type std::vector<LockerUploadRequest>::size() const;
