#pragma once
#include <windows.h>
#include <string.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

struct ProtoHttpRef;

namespace Online {
class HttpRequest;

// A queued request, 0x40 bytes: constructor 0x00474130, destructor 0x004750A0,
// copy constructor 0x00475100. HttpManager::QueueRequest fills it from an HttpRequest; InitiateRequest sends it.
class HttpRecord {
public:
    HttpRecord();
    HttpRecord(const HttpRecord& other);
    ~HttpRecord();
    unsigned char isPost;      // +0x00
    unsigned type;             // +0x04
    ECBase::ECString body;     // +0x08: the query string (GET) or the posted body (POST)
    ECBase::ECString headers;  // +0x24: appended to the request ('apnd')
};
}

// Out of line in the exe for this element (0x0048F780): the element, or s_default past the end.
template<> Online::HttpRecord& ECBase::ECDynArray<Online::HttpRecord>::operator[](unsigned int n);

// A received response, 0x24 bytes (the address library's OnlineRec24): the request type, the HTTP status, the text.
struct OnlineRec24 {
    int id;                    // +0x00
    int status;                // +0x04
    ECBase::ECString payload;  // +0x08
};

class HttpManager {
public:
    ProtoHttpRef* proto;   // +0x00
    int unk4;              // +0x04
    int unk8;              // +0x08: bytes downloaded so far
    DWORD tick;            // +0x0C
    union {
        int unk10[4];
        struct {
            char* data;    // +0x10
            int total;     // +0x14
            int sent;      // +0x18
            int unk1c;     // +0x1C
        };
    };
    int field20;           // +0x20
    unsigned char flag24;  // +0x24
    unsigned char flag25;  // +0x25
    char name[32];         // +0x26
    char pad46[2];
    int field48;           // +0x48: the type of the request in flight
    int unk4c;             // +0x4C: the downloaded text
    union {
        int unk50;
        int state;         // +0x50: 0 idle, 1 downloading, 2 uploading
    };
    ECBase::ECDynArray<Online::HttpRecord> queue;  // +0x54
    ECBase::ECDynArray<OnlineRec24> records;       // +0x64

    HttpManager();
    ~HttpManager();
    void Abort();
    void CreateSession();
    int GetResponseStatusCode();
    bool IsQueued(Online::HttpRecord* record);
    int InitiateRequest(Online::HttpRecord* request);
    // 0x0048FF50 reads only its arguments; UpdateUpload passes the session handle by reference (its address is this).
    int CheckDone(ProtoHttpRef*& ref, const char* label);
    void UpdateUpload();
    void Shutdown();
    void QueueRequest(Online::HttpRequest* request);
    void QueueResponse(void* body, int length);
    void UpdateDownload();
    void Update();
};
