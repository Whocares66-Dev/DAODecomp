#include <StdWString.h>

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const ECString& other);
    ECString* Assign(const wchar_t* value);
};
}

class LocString {
public:
    LocString(unsigned stringId);
    ECBase::ECString& GetText();

    unsigned char resolved, unk1, unk2, unk3;
    unsigned stringId;
    std::wstring text;
    unsigned char tlkFlag, hasText, isLiteral, pad27;
};

struct FindResult;
namespace std {
struct TreeNode;
template<class K, class V> class map {
public:
    FindResult find_pair(const K& key);

    int unk0;
    TreeNode* head;
    unsigned size;
};
}

struct FindResult {
    std::map<std::wstring, std::wstring>* owner;
    std::TreeNode* node;
    bool found;

    __forceinline bool CopyFrom(const FindResult& other) {
        std::TreeNode* nextNode = other.node;
        std::map<std::wstring, std::wstring>* nextOwner = other.owner;
        bool success = other.found;
        node = nextNode;
        owner = nextOwner;
        found = success;
        return success;
    }
};

template<class T> class WStringMap : public std::map<std::wstring, T> {
public:
    ECBase::ECString* GetFoundValue(const FindResult& result);
};

namespace ECFileAccess {
class ImageTextInfo {
public:
    WStringMap<std::wstring> entries;
    std::wstring defaultKey;
    std::wstring defaultValue;
};

class JPGFileAccess {
public:
    void PostScreenshotToOnlineFeatures(ImageTextInfo* info);

    char pad0[0x90];
    std::wstring name;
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

class LockerUploadRequest {
public:
    LockerUploadRequest();
    LockerUploadRequest(const LockerUploadRequest&);
    ~LockerUploadRequest();

    int unk0, unk4;
    std::wstring name8;
    ECBase::ECString name24, name40;
    int unk5C, unk60;
    unsigned char flags[4];
};

class OnlineFeatures {
public:
    int QueueLockerUpload(LockerUploadRequest request);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

static __forceinline void UploadScreenshot(const std::wstring& name, int kind) {
    LockerUploadRequest request;
    request.name8 = name;
    request.name40.Assign(L"Screenshot");
    request.unk5C = 0xce9;
    request.unk60 = kind;
    request.name24.Assign(L"");
    request.flags[0] = 1;
    request.flags[2] = 1;
    EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(request);
}

// FUNCTION: 0x004E3030
void ECFileAccess::JPGFileAccess::PostScreenshotToOnlineFeatures(ImageTextInfo* info) {
    if (!g_ClientOptions || !info || !g_ClientOptions->unk2C0.GetByte_0xC() || !EclipseGame::Get())
        return;

    FindResult result;
    bool found = result.CopyFrom(info->entries.find_pair(L"Type"));
    if (!found)
        return;

    ECBase::ECString* type = info->entries.GetFoundValue(result);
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
