#pragma once
#include <windows.h>
#include <string.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace DirtySDK
{
struct ProtoHttpRef;
}

namespace Online
{
class HttpRequest;

// A queued request, 0x40 bytes: constructor 0x00474130, destructor 0x004750A0,
// copy constructor 0x00475100. HttpManager::QueueRequest fills it from an
// HttpRequest; InitiateRequest sends it.
class HttpRecord
{
  public:
    HttpRecord() : isPost(false), type(0)
    {
    }
    unsigned char isPost;     // +0x00
    unsigned type;            // +0x04
    ECBase::ECString body;    // +0x08: the query string (GET) or the posted body (POST)
    ECBase::ECString headers; // +0x24: appended to the request ('apnd')
};
} // namespace Online

// Out of line in the exe for this element (0x0048F780): the element, or
// s_default past the end.
template <> Online::HttpRecord &ECBase::ECDynArray<Online::HttpRecord>::operator[](unsigned int n);
template <> void ECBase::ECDynArray<Online::HttpRecord>::RemoveAt(unsigned int index); // 0x004906B0
template <> void ECBase::ECDynArray<Online::HttpRecord>::Clear(bool release); // 0x00485340

// A received response, 0x24 bytes (the address library's OnlineRec24): the
// request type, the HTTP status, the text.
struct OnlineRec24
{
    int id;                   // +0x00
    int status;               // +0x04
    ECBase::ECString payload; // +0x08
};

class HttpManager
{
  public:
    DirtySDK::ProtoHttpRef *proto;  // +0x00
    int unk4;                       // +0x04
    int downloadedBytes;            // +0x08
    DWORD tick;                     // +0x0C
    char *data;                     // +0x10: upload buffer
    int total;                      // +0x14: total upload bytes
    int sent;                       // +0x18: bytes uploaded
    int unk1c;                      // +0x1C
    int httpVerbosity;              // +0x20
    unsigned char flag24;           // +0x24
    unsigned char uploadEndPending; // +0x25
    char name[32];                  // +0x26
    char pad46[2];
    int activeRequestType;                        // +0x48: the type of the request in flight
    char *downloadBuffer;                         // +0x4C: the downloaded text
    int state;                                    // +0x50: 0 idle, 1 downloading, 2 uploading
    ECBase::ECDynArray<Online::HttpRecord> queue; // +0x54
    ECBase::ECDynArray<OnlineRec24> records;      // +0x64

    HttpManager();
    ~HttpManager();
    void Abort();
    void CreateSession();
    int GetResponseStatusCode();
    bool IsQueued(Online::HttpRecord *record);
    int InitiateRequest(Online::HttpRecord *request);
    // 0x0048FF50 reads only its arguments; UpdateUpload passes the session handle
    // by reference (its address is this).
    int CheckDone(DirtySDK::ProtoHttpRef *&ref, const char *label);
    void UpdateUpload();
    void Shutdown();
    void QueueRequest(Online::HttpRequest *request);
    void QueueResponse(char *body, int length);
    void UpdateDownload();
    void Update();
};
