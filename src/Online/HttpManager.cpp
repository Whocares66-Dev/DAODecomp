#include "PCH/OnlinePCH.h"
#include "Math/MathEpsilon.h"
#include <limits>

// File-scope math constants in .rdata (0x00AEBA1C..0x00AEBA27) preceding ATL statreg pointers.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kHttpManagerEpsilon = 0.000001f; // 0x00AEBA1C
extern const float kHttpManagerPi = 3.1415927f;     // 0x00AEBA20
extern const float kHttpManagerZero = 0.0f;         // 0x00AEBA24

#include "ATL/statreg.h"
#include "HttpManager.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "Online/HttpRequest.h"
#include "OnlineFeatures.h"
#include "GameModePregame.h"
#include "DirtySDK/ProtoHttp.h"

void OnlineDebugOutput(int, const char *);

__forceinline void LOG(ECBase::ECString &s)
{
    OnlineDebugOutput(0, s.ToNarrow().c_str());
}

// From src/Online/0x0048F720_HttpManager_Abort.cpp
// FUNCTION: 0x0048F720
void HttpManager::Abort()
{
    if (proto != 0)
    {
        DirtySDK::ProtoHttpAbort(proto);
    }
}

// From src/Online/0x0048F730_HttpManager_CreateSession.cpp
// FUNCTION: 0x0048F730
void HttpManager::CreateSession()
{
    if (proto == 0)
    {
        proto = DirtySDK::ProtoHttpCreate(0x2000);
        tick = GetTickCount();
        DirtySDK::ProtoHttpControl(proto, 0x74696d65, 0x61a8, 0, 0);
        DirtySDK::ProtoHttpControl(proto, 0x7370616d, httpVerbosity, 0, 0);
    }
}

template <> void ECBase::ECDynArray<Online::HttpRecord>::RemoveAt(unsigned int index);
// Defined out of line in OnlineFeatures.cpp (0x00485340).
template <> void ECBase::ECDynArray<Online::HttpRecord>::Clear(bool release);

// This element type's element-or-default access: out of line in the exe, with
// HttpManager's code (HttpManager.h declares the specialization).
// FUNCTION: 0x0048F780
template <> __declspec(noinline) Online::HttpRecord &ECBase::ECDynArray<Online::HttpRecord>::operator[](unsigned int n)
{
    if (n < this->size())
        return std::vector<Online::HttpRecord>::operator[](n);
    return s_default;
}

// From src/Online/0x0048F7C0_HttpManager_GetResponseStatusCode.cpp
// FUNCTION: 0x0048F7C0
int HttpManager::GetResponseStatusCode()
{
    char buf[1024];
    int result = 0;
    if (DirtySDK::ProtoHttpStatus(proto, 0x68747874, buf, 0x400) >= 0)
    {
        ECBase::ECString text(buf);
        ECBase::ECString space;
        ECBase::ECString unused;
        {
            ECBase::ECString sep(" ");
            space = sep;
        }
        int idx = text.Find(space.c_str(), 0);
        if (idx >= 0)
        {
            ECBase::ECString sub;
            sub = text.CheckedSubstring(space.length() + idx, (unsigned)-1);
            result = ((ECBase::ECString *)&sub)->WideToLongSigned();
        }
    }
    return result;
}

// From src/Online/0x0048F980_HttpManager_IsQueued.cpp
// FUNCTION: 0x0048F980
bool HttpManager::IsQueued(Online::HttpRecord *record)
{
    bool result = false;
    int count = queue.size();
    for (int i = 0; i < count; ++i)
    {
        if (queue.GetOrDefault(i)->type == record->type && queue.GetOrDefault(i)->headers == record->headers &&
            queue.GetOrDefault(i)->body == record->body && queue.GetOrDefault(i)->isPost == record->isPost)
        {
            result = true;
            break;
        }
    }
    return result;
}

// From src/Online/0x0048FA90_HttpManager_InitiateRequest.cpp
// FUNCTION: 0x0048FA90
int HttpManager::InitiateRequest(Online::HttpRecord *request)
{
    if (!proto)
        return -1;
    ECBase::ECString text;
    switch (request->type)
    {
    case 0xb:
        text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(6);
        break;
    case 0x15:
        text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(2);
        break;
    case 0x16:
        text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(3);
        break;
    case 0x17:
        text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(5);
        break;
    case 0x18:
        text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(4);
        break;
    case 0x19:
        text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(7);
        break;
    case 0x1a:
        text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(8);
        break;
    default:
        return -1;
    }
    state = 1;
    activeRequestType = request->type;
    DirtySDK::ProtoHttpControl(proto, 0x61706e64, 0, 0, request->headers.ToNarrow().c_str());
    int result;
    if (request->isPost)
    {
        result = DirtySDK::ProtoHttpPost(proto, text.ToNarrow().c_str(), request->body.ToNarrow().c_str(),
                                         request->body.length(), 0);
        if (result != request->body.length())
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L"InitiateRequest(): ProtoHttpPost() returned an error (%d)", result);
            OnlineDebugOutput(0, msg.ToNarrow().c_str());
        }
    }
    else
    {
        text.append(request->body);
        result = DirtySDK::ProtoHttpGet(proto, text.ToNarrow().c_str(), 0);
    }
    return result;
}

// From src/Online/0x0048FF50_HttpManager_CheckDone.cpp
// FUNCTION: 0x0048FF50
int HttpManager::CheckDone(DirtySDK::ProtoHttpRef *&ref, const char *label)
{
    ECBase::ECString msg;
    int result = DirtySDK::ProtoHttpStatus(ref, 0x646f6e65, 0, 0);
    if (result == 0)
    {
        return 0;
    }
    int code = DirtySDK::ProtoHttpStatus(ref, 0x636f6465, 0, 0);
    switch ((code / 100) * 100)
    {
    case 200:
        ECBase::ECString::Format(&msg, L"%s: success (%d)", label, code);
        OnlineDebugOutput(0, msg.ToNarrow().c_str());
        break;
    case 400:
        ECBase::ECString::Format(&msg, L"%s: client error %d", label, code);
        OnlineDebugOutput(0, msg.ToNarrow().c_str());
        break;
    case 500:
        ECBase::ECString::Format(&msg, L"%s: server error %d", label, code);
        OnlineDebugOutput(0, msg.ToNarrow().c_str());
        break;
    default:
        ECBase::ECString::Format(&msg, L"%s: unexpected result code %d", label, code);
        OnlineDebugOutput(0, msg.ToNarrow().c_str());
        break;
    }
    return result;
}

// From src/Online/0x00490220_HttpManager_UpdateUpload.cpp
// FUNCTION: 0x00490220
void HttpManager::UpdateUpload()
{
    ECBase::ECString label(name);
    ECBase::ECString msg;
    if (state == 2)
    {
        if (sent < total)
        {
            int n = DirtySDK::ProtoHttpSend(proto, data + sent, total - sent);
            if (n > 0)
            {
                sent += n;
                ECBase::ECString::Format(&msg, L"%s: uploaded %d bytes", label.c_str(), sent);
                LOG(msg);
            }
        }
        if (uploadEndPending == 1 && sent == total)
        {
            DirtySDK::ProtoHttpSend(proto, 0, 0);
            uploadEndPending = 0;
        }
        DirtySDK::ProtoHttpUpdate(proto);
        char buf[0x400];
        int status = DirtySDK::ProtoHttpStatus(proto, 0x696e666f, buf, 0x400);
        if ((status / 100) * 100 == 100)
        {
            ECBase::ECString hdr(buf);
            ECBase::ECString::Format(&msg,
                                     L"http: received %d response "
                                     L"header\n----------------------------------\n%"
                                     L"s----------------------------------\n",
                                     status, hdr.c_str());
            LOG(msg);
        }
        int done = CheckDone(proto, name);
        if (done != 0)
        {
            if (done > 0)
            {
                int elapsed = GetTickCount() - tick;
                ECBase::ECString::Format(&msg, L"%s: upload complete (%d bytes)", label.c_str(), sent);
                LOG(msg);
                int bytes = sent;
                float fe = (float)elapsed;
                ECBase::ECString::Format(&msg, L"pload time: %d bytes in %.2f seconds (%.3f k/sec)", bytes, fe / 1000.0,
                                         (bytes * 1000.0) / (fe * 1024.0));
                LOG(msg);
                memset(buf, 0, 0x400);
                if (DirtySDK::ProtoHttpRecv(proto, buf, 1, 0x400) > 0)
                {
                    ECBase::ECString res(buf);
                    ECBase::ECString::Format(&msg, L"http result:\n%s", res.c_str());
                    OnlineDebugOutput(0, msg.ToNarrow().c_str());
                }
            }
            state = 0;
        }
    }
}

// FUNCTION: 0x004906B0
template <> void ECBase::ECDynArray<Online::HttpRecord>::RemoveAt(unsigned int index)
{
    if (this->RawFirst() && index < this->size())
    {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// From src/Online/0x004908A0_HttpManager_HttpManager.cpp
// FUNCTION: 0x004908A0
HttpManager::~HttpManager()
{
    if (proto != 0)
    {
        DirtySDK::ProtoHttpDestroy(proto);
        proto = 0;
    }
}

// From src/Online/0x00490B20_HttpManager_HttpManager.cpp
// FUNCTION: 0x00490B20
HttpManager::HttpManager() : queue(0), records(0)
{
    flag24 = 0;
    uploadEndPending = 0;
    downloadedBytes = 0;
    proto = 0;
    total = 0;
    httpVerbosity = 5;
    unk1c = 0;
    sent = 0;
    data = 0;
    unk4 = 0;
    state = 0;
    tick = 0;
    downloadBuffer = 0;
    ECBase::ECString key("Dragon Age : HttpManager");
    strncpy(name, key.ToNarrow().c_str(), 0x20);
}

// From src/Online/0x00490C20_HttpManager_Shutdown.cpp
// FUNCTION: 0x00490C20
void HttpManager::Shutdown()
{
    queue.Clear(false);
    if (proto != 0)
    {
        DirtySDK::ProtoHttpDestroy(proto);
        proto = 0;
    }
}

// From src/Online/0x00490C50_HttpManager_QueueRequest.cpp
// FUNCTION: 0x00490C50
void HttpManager::QueueRequest(Online::HttpRequest *request)
{
    Online::HttpRecord rec;
    rec.isPost = request->enabled;
    rec.type = request->type;
    request->BuildHeaders(rec.headers);
    request->BuildQueryString(rec.body);
    if (!IsQueued(&rec))
    {
        queue.push_back(rec);
    }
}

// From src/Online/0x00490D10_HttpManager_QueueResponse.cpp
// FUNCTION: 0x00490D10
void HttpManager::QueueResponse(void *body, int length)
{
    ECBase::ECString text((const char *)body, length);
    OnlineRec24 rec;
    rec.id = activeRequestType;
    rec.payload = text;
    rec.status = GetResponseStatusCode();
    records.push_back(rec);
}

// From src/Online/0x00490DE0_HttpManager_UpdateDownload.cpp
// FUNCTION: 0x00490DE0
void HttpManager::UpdateDownload()
{
    if (state == 1)
    {
        ECBase::ECString label(name);
        ECBase::ECString text;
        DirtySDK::ProtoHttpUpdate(proto);
        char recv[0x400];
        int n = DirtySDK::ProtoHttpRecv(proto, recv, 1, 0x400);
        while (n > 0)
        {
            char *dst;
            if (downloadBuffer == 0)
            {
                dst = (char *)::operator new(n + 1);
                memset(dst, 0, n + 1);
                strncpy(dst, recv, n);
            }
            else
            {
                dst = (char *)::operator new(downloadedBytes + n + 1);
                memset(dst, 0, downloadedBytes + n + 1);
                strncpy(dst, downloadBuffer, downloadedBytes);
                strncat(dst + downloadedBytes, recv, n);
                if (downloadBuffer != 0)
                {
                    ::operator delete(downloadBuffer);
                    downloadBuffer = 0;
                }
            }
            downloadedBytes += n;
            downloadBuffer = dst;
            ECBase::ECString::Format(&text, L"%s: http response - length(%d)\n", label.c_str(), n);
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            OnlineDebugOutput(0, recv);
            n = DirtySDK::ProtoHttpRecv(proto, recv, 1, 0x400);
        }
        if (n < 0 && n != -3)
        {
            int elapsed = (int)(GetTickCount() - tick);
            const wchar_t *labelText = label.c_str();
            ECBase::ECString::Format(&text, L"%s: download complete (%d bytes)", labelText, downloadedBytes);
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            const wchar_t *labelText2 = label.c_str();
            int bytes = downloadedBytes;
            float secs = (float)elapsed;
            ECBase::ECString::Format(&text, L"%s: download time: %d bytes in %.2f seconds (%.3f k/sec)", labelText2,
                                     bytes, (double)secs / 1000.0, ((double)bytes * 1000.0) / ((double)secs * 1024.0));
            OnlineDebugOutput(0, text.ToNarrow().c_str());
            QueueResponse(downloadBuffer, downloadedBytes);
            downloadedBytes = 0;
            total = 0;
            unk1c = 0;
            sent = 0;
            if (data != 0)
            {
                ::operator delete(data);
                data = 0;
            }
            unk4 = 0;
            tick = 0;
            if (downloadBuffer != 0)
            {
                ::operator delete(downloadBuffer);
                downloadBuffer = 0;
            }
            state = 0;
        }
    }
}

// From src/Online/0x00491180_HttpManager_Update.cpp
// FUNCTION: 0x00491180
void HttpManager::Update()
{
    if (proto == 0)
        return;
    if (state != 0)
    {
        if (state == 1)
        {
            UpdateDownload();
            return;
        }
        if (state == 2)
        {
            UpdateUpload();
        }
        return;
    }
    if (queue.size() > 0)
    {
        InitiateRequest(&queue[0]);
        queue.RemoveAt(0);
    }
}

float DAT_00c2af68 = std::numeric_limits<float>::infinity();
double DAT_00c2af60 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00ACE8A0 `dynamic initializer for 'DAT_00c2af68''
// FUNCTION: 0x00ACE8B0 `dynamic initializer for 'DAT_00c2af60''
// FUNCTION: 0x00ACE8C0 `dynamic initializer for 'ECBase::ECDynArray<Online::HttpRecord>::s_default''
// FUNCTION: 0x00AD55D0 `dynamic atexit destructor for 'ECBase::ECDynArray<Online::HttpRecord>::s_default''
