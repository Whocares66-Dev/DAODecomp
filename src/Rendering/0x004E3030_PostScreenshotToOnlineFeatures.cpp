#define wstring VerifiedWString
#include "ECBase/ECString.h"
#undef wstring
#include <StdWString.h>
#define std ImageTextStd
#include "ECFileAccess/ImageTextInfo.h"
#undef std
#define std LockerStd
#include "LockerUploadRequest.h"
#undef std

class LocString {
public:
    LocString(unsigned stringId);
    ECBase::ECString& GetText();

    unsigned char resolved, unk1, unk2, unk3;
    unsigned stringId;
    ECBase::ECString text;
    unsigned char tlkFlag, hasText, isLiteral, pad27;
};

struct FindResult {
    ImageTextStd::map<ImageTextStd::wstring, ImageTextStd::wstring>* owner;
    ImageTextStd::TreeNode* node;
    bool found;

    __forceinline bool CopyFrom(const FindResult& other) {
        ImageTextStd::TreeNode* nextNode = other.node;
        ImageTextStd::map<ImageTextStd::wstring, ImageTextStd::wstring>* nextOwner = other.owner;
        bool success = other.found;
        node = nextNode;
        owner = nextOwner;
        found = success;
        return success;
    }
};

// Supply the lookup interface over the verified map layout.
namespace std {
template<class K, class V> class map : public ImageTextStd::map<K, V> {
public:
    FindResult find_pair(const K& key);
};
}
template<class T> class WStringMap : public std::map<ECBase::ECString, T> {
public:
    ECBase::ECString* GetFoundValue(const FindResult& result);
};

namespace ECFileAccess {
class JPGFileAccess {
public:
    void PostScreenshotToOnlineFeatures(ImageTextInfo* info);

    char pad0[0x90];
    ECBase::ECString name;
};
}

class Stub {
public:
    bool GetByte_0xC();
};

class CClientOptions {
public:
    char pad0[0x2C0];
    Stub unk2C0;
};
extern CClientOptions* g_ClientOptions;

class OnlineFeatures {
public:
    int QueueLockerUpload(LockerUploadRequest request);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

struct UploadRequestStorage : LockerUploadRequest {
    char securityBuffer[0];
};

static __forceinline void UploadScreenshot(const ECBase::ECString& name, int kind) {
    UploadRequestStorage request;
    reinterpret_cast<ECBase::ECString&>(request.name8) = name;
    reinterpret_cast<ECBase::ECString&>(request.name40).Assign(L"Screenshot");
    request.unk5C = 0xce9;
    request.unk60 = kind;
    reinterpret_cast<ECBase::ECString&>(request.name24).Assign(L"");
    request.unk64 = 1;
    request.unk66 = 1;
    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(request);
}

// FUNCTION: 0x004E3030
void ECFileAccess::JPGFileAccess::PostScreenshotToOnlineFeatures(ImageTextInfo* info) {
    if (!g_ClientOptions || !info || !g_ClientOptions->unk2C0.GetByte_0xC() || !EclipseGame::Get())
        return;

    FindResult result;
    bool found = result.CopyFrom(reinterpret_cast<WStringMap<ECBase::ECString>&>(info->entries).find_pair(L"Type"));
    if (!found)
        return;

    ECBase::ECString* type = reinterpret_cast<WStringMap<ECBase::ECString>&>(info->entries).GetFoundValue(result);
    int kind;
    bool firstMatch = (*type == LocString(0x61bbc).GetText());
    if (firstMatch) {
        kind = 5;
    } else {
        bool secondMatch = (*type == LocString(0x61bbb).GetText());
        if (!secondMatch)
            return;
        kind = 6;
    }
    UploadScreenshot(name, kind);
}
