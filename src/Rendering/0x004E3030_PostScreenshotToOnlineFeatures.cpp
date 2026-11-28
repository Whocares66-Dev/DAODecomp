#include "ECBase/ECString.h"
#include "ECFileAccess/ImageTextInfo.h"
#define std LockerStd
#include "LockerUploadRequest.h"
#undef std

class LocString
{
  public:
    LocString(unsigned stringId);
    ECBase::ECString &GetText();

    unsigned char resolved, unk1, unk2, unk3;
    unsigned stringId;
    ECBase::ECString text;
    unsigned char tlkFlag, hasText, isLiteral, pad27;
};

struct FindResult
{
    std::map<ECBase::ECString, ECBase::ECString> *owner;
    void *node;
    bool found;

    __forceinline bool CopyFrom(const FindResult &other)
    {
        void *nextNode = other.node;
        std::map<ECBase::ECString, ECBase::ECString> *nextOwner = other.owner;
        bool success = other.found;
        node = nextNode;
        owner = nextOwner;
        found = success;
        return success;
    }
};

template <class T> class WStringMap : public std::map<ECBase::ECString, T>
{
  public:
    FindResult find_pair(const ECBase::ECString &key);
    ECBase::ECString *GetFoundValue(const FindResult &result);
};

namespace ECFileAccess
{
class JPGFileAccess
{
  public:
    void PostScreenshotToOnlineFeatures(ImageTextInfo *info);

    char pad0[0x90];
    ECBase::ECString name;
};
} // namespace ECFileAccess

#include "Stub.h"

class CClientOptions
{
  public:
    char pad0[0x2C0];
    Stub unk2C0;
};
extern CClientOptions *g_ClientOptions;

class OnlineFeatures
{
  public:
    int QueueLockerUpload(LockerUploadRequest request);
};

#include "EclipseGame.h"

struct UploadRequestStorage : LockerUploadRequest
{
    char securityBuffer[0];
};

static __forceinline void UploadScreenshot(const ECBase::ECString &name, int kind)
{
    UploadRequestStorage request;
    reinterpret_cast<ECBase::ECString &>(request.fileName) = name;
    reinterpret_cast<ECBase::ECString &>(request.description).Assign(L"Screenshot");
    request.resourceType = 0xce9;
    request.category = kind;
    reinterpret_cast<ECBase::ECString &>(request.directory).Assign(L"");
    request.overwrite = 1;
    request.silent = 1;
    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(request);
}

// FUNCTION: 0x004E3030
void ECFileAccess::JPGFileAccess::PostScreenshotToOnlineFeatures(ImageTextInfo *info)
{
    if (!g_ClientOptions || !info || !g_ClientOptions->unk2C0.GetByte_0xC() || !EclipseGame::Get())
        return;

    FindResult result;
    bool found = result.CopyFrom(reinterpret_cast<WStringMap<ECBase::ECString> &>(info->entries).find_pair(L"Type"));
    if (!found)
        return;

    ECBase::ECString *type = reinterpret_cast<WStringMap<ECBase::ECString> &>(info->entries).GetFoundValue(result);
    int kind;
    bool firstMatch = (*type == LocString(0x61bbc).GetText());
    if (firstMatch)
    {
        kind = 5;
    }
    else
    {
        bool secondMatch = (*type == LocString(0x61bbb).GetText());
        if (!secondMatch)
            return;
        kind = 6;
    }
    UploadScreenshot(name, kind);
}
