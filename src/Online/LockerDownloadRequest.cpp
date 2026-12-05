#include "PCH/OnlinePCH.h"
#include "LockerUploadRequest.h"
#include "LockerDownloadRequest.h"
#include "Fesl/TxnPacket.h"
#include "LockerManager.h"
#include "ECBase/ECString.h"
#include "ServiceHubImpl.h"
#include "Fesl/FeslUnknown_00421E00.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"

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
