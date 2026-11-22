#include "../../include/HttpManager.h"
namespace DirtySDK { void ProtoHttpAbort(ProtoHttpRef*); ProtoHttpRef* ProtoHttpCreate(int); void ProtoHttpControl(ProtoHttpRef*,int,int,int,int); int ProtoHttpStatus(ProtoHttpRef*,int,char*,int); int ProtoHttpStatus(int,int,int,int); int ProtoHttpPost(ProtoHttpRef*,const char*,const char*,int,int) throw(); int ProtoHttpGet(ProtoHttpRef*,const char*,int) throw(); int ProtoHttpControl(ProtoHttpRef*,int,int,int,const char*) throw(); int ProtoHttpSend(ProtoHttpRef*,const char*,int); void ProtoHttpUpdate(ProtoHttpRef*); int ProtoHttpRecv(ProtoHttpRef*,void*,int,int); void ProtoHttpDestroy(ProtoHttpRef*) throw(); }
class String {public: long WideToLongSigned();};
namespace Stub {void NoOp(int,const char*); void NoOp(int,void*); void NoOp(int,const wchar_t*);}
class OnlineFeatures {public: std::wstring GetResultText(int);}; class EclipseGame {public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures();};
namespace ECMemory {void operator_delete(void*);}
namespace Online {class HttpRecord {public: HttpRecord(); ~HttpRecord(); unsigned char unk00; int unk04;}; class HttpRequest {public: unsigned char flag0; int unk4; void BuildHeaders(void*); void BuildQueryString(void*);};}
void* __cdecl operator_new(unsigned);
__forceinline void LOG(std::wstring& s) {Stub::NoOp(0,s.FUN_004C3AE0().c_str());}
// From src/Online/0x0048F720_HttpManager_Abort.cpp
// FUNCTION: 0x0048F720
void HttpManager::Abort()
{
    if (proto != 0) {
        DirtySDK::ProtoHttpAbort(proto);
    }
}

// From src/Online/0x0048F730_HttpManager_CreateSession.cpp
// FUNCTION: 0x0048F730
void HttpManager::CreateSession()
{
    if (proto == 0) {
        proto = DirtySDK::ProtoHttpCreate(0x2000);
        tick = GetTickCount();
        DirtySDK::ProtoHttpControl(proto, 0x74696d65, 0x61a8, 0, 0);
        DirtySDK::ProtoHttpControl(proto, 0x7370616d, field20, 0, 0);
    }
}

// From src/Online/0x0048F7C0_HttpManager_GetResponseStatusCode.cpp
// FUNCTION: 0x0048F7C0
int HttpManager::GetResponseStatusCode()
{
    char buf[1024];
    int result = 0;
    if (DirtySDK::ProtoHttpStatus(proto, 0x68747874, buf, 0x400) >= 0) {
        std::wstring text(buf);
        std::wstring space;
        std::wstring unused;
        {
            std::wstring sep(" ");
            space = sep;
        }
        int idx = ((ECBase::ECString*)&text)->Find(space.c_str(), 0);
        if (idx >= 0) {
            std::wstring sub;
            sub = text.substr(space.size + idx, (unsigned)-1);
            result = ((String*)&sub)->WideToLongSigned();
        }
    }
    return result;
}

#define queue (*(ECBase::ECDynArray<ECBase::OnlineRec40A>*)&this->queue)
// From src/Online/0x0048F980_HttpManager_IsQueued.cpp
// FUNCTION: 0x0048F980
bool HttpManager::IsQueued(void* request) {
 ECBase::OnlineRec40A& r = *(ECBase::OnlineRec40A*)request;
 bool result = false;
 int count = queue.size();
 for (int i=0; i<count; ++i) {
  if (queue[i].unk4 == r.unk4 && queue[i].unk24 == r.unk24 && queue[i].unk8 == r.unk8 && queue[i].unk0 == r.unk0) { result = true; break; }
 }
 return result;
}

#undef queue
// From src/Online/0x0048FA90_HttpManager_InitiateRequest.cpp
// FUNCTION: 0x0048FA90
int HttpManager::InitiateRequest(HttpRequest* request) {
 if (!proto) return -1;
 std::wstring text;
 switch(request->type) {
 case 0xb: text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(6); break;
 case 0x15: text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(2); break;
 case 0x16: text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(3); break;
 case 0x17: text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(5); break;
 case 0x18: text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(4); break;
 case 0x19: text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(7); break;
 case 0x1a: text = EclipseGame::Get()->GetOnlineFeatures()->GetResultText(8); break;
 default: return -1;
 }
 unk50=1; field48=request->type;
 DirtySDK::ProtoHttpControl(proto,0x61706e64,0,0,request->url.FUN_004C3AE0().c_str());
 int result;
 if (request->isPost) {
 result=DirtySDK::ProtoHttpPost(proto,text.FUN_004C3AE0().c_str(),request->body.FUN_004C3AE0().c_str(),request->body.length(),0);
 if (result != request->body.length()) { std::wstring msg; ECBase::ECString::Format(&msg,L"InitiateRequest(): ProtoHttpPost() returned an error (%d)",result); Stub::NoOp(0,msg.FUN_004C3AE0().c_str()); }
 } else { text.append(request->body); result=DirtySDK::ProtoHttpGet(proto,text.FUN_004C3AE0().c_str(),0); }
 return result;
}

// From src/Online/0x0048FF50_HttpManager_CheckDone.cpp
// FUNCTION: 0x0048FF50
int __stdcall HttpManager::CheckDone(void* self, void* label)
{
    std::wstring msg;
    int result = DirtySDK::ProtoHttpStatus(*(int*)self, 0x646f6e65, 0, 0);
    if (result == 0) {
        return 0;
    }
    int code = DirtySDK::ProtoHttpStatus(*(int*)self, 0x636f6465, 0, 0);
    switch ((code / 100) * 100) {
    case 200:
        ECBase::ECString::Format(&msg, (unsigned short*)L"%s: success (%d)", label, code);
        Stub::NoOp(0, msg.FUN_004C3AE0().c_str());
        break;
    case 400:
        ECBase::ECString::Format(&msg, (unsigned short*)L"%s: client error %d", label, code);
        Stub::NoOp(0, msg.FUN_004C3AE0().c_str());
        break;
    case 500:
        ECBase::ECString::Format(&msg, (unsigned short*)L"%s: server error %d", label, code);
        Stub::NoOp(0, msg.FUN_004C3AE0().c_str());
        break;
    default:
        ECBase::ECString::Format(&msg, (unsigned short*)L"%s: unexpected result code %d", label, code);
        Stub::NoOp(0, msg.FUN_004C3AE0().c_str());
        break;
    }
    return result;
}

// From src/Online/0x00490220_HttpManager_UpdateUpload.cpp
// FUNCTION: 0x00490220
void HttpManager::UpdateUpload()
{
    std::wstring label(name);
    std::wstring msg;
    if (state == 2) {
        if (sent < total) {
            int n = DirtySDK::ProtoHttpSend(proto, data + sent, total - sent);
            if (n > 0) {
                sent += n;
                ECBase::ECString::Format(&msg, (unsigned short*)L"%s: uploaded %d bytes", label.c_str(), sent);
                LOG(msg);
            }
        }
        if (flag25 == 1 && sent == total) {
            DirtySDK::ProtoHttpSend(proto, 0, 0);
            flag25 = 0;
        }
        DirtySDK::ProtoHttpUpdate(proto);
        char buf[0x400];
        int status = DirtySDK::ProtoHttpStatus(proto, 0x696e666f, buf, 0x400);
        if ((status / 100) * 100 == 100) {
            std::wstring hdr(buf);
            ECBase::ECString::Format(&msg, (unsigned short*)L"http: received %d response header\n----------------------------------\n%s----------------------------------\n", status, hdr.c_str());
            LOG(msg);
        }
        int done = CheckDone(this, name);
        if (done != 0) {
            if (done > 0) {
                int elapsed = GetTickCount() - tick;
                ECBase::ECString::Format(&msg, (unsigned short*)L"%s: upload complete (%d bytes)", label.c_str(), sent);
                LOG(msg);
                int bytes = sent;
                float fe = (float)elapsed;
                ECBase::ECString::Format(&msg, (unsigned short*)L"pload time: %d bytes in %.2f seconds (%.3f k/sec)", bytes, fe / 1000.0, (bytes * 1000.0) / (fe * 1024.0));
                LOG(msg);
                memset(buf, 0, 0x400);
                if (DirtySDK::ProtoHttpRecv(proto, buf, 1, 0x400) > 0) {
                    std::wstring res(buf);
                    ECBase::ECString::Format(&msg, (unsigned short*)L"http result:\n%s", res.c_str());
                    Stub::NoOp(0, msg.FUN_004C3AE0().c_str());
                }
            }
            state = 0;
        }
    }
}

#define pad64 records
// From src/Online/0x004908A0_HttpManager_HttpManager.cpp
// FUNCTION: 0x004908A0
HttpManager::~HttpManager()
{
    if (proto != 0) {
        DirtySDK::ProtoHttpDestroy(proto);
        proto = 0;
    }
}

#undef pad64
// From src/Online/0x00490B20_HttpManager_HttpManager.cpp
// FUNCTION: 0x00490B20
HttpManager::HttpManager() : queue(0), records(0)
{
    int tmp[7];
    flag24 = 0;
    flag25 = 0;
    unk8 = 0;
    proto = 0;
    unk10[1] = 0;
    field20 = 5;
    unk10[3] = 0;
    unk10[2] = 0;
    unk10[0] = 0;
    unk4 = 0;
    unk50 = 0;
    tick = 0;
    unk4c = 0;
    std::wstring key("Dragon Age : HttpManager");
    int* p = key.FUN_004C3AE0(tmp);
    const char* src;
    if ((unsigned)p[6] >= 0x10) {
        src = (const char*)p[1];
    } else {
        src = (const char*)(p + 1);
    }
    strncpy(name, src, 0x20);
    if ((unsigned)tmp[6] >= 0x10) {
        ECMemory::operator_delete((void*)tmp[1]);
    }
}

#define recs queue
// From src/Online/0x00490C20_HttpManager_Shutdown.cpp
// FUNCTION: 0x00490C20
void HttpManager::Shutdown()
{
    recs._Tidy(0);
    if (proto != 0) {
        DirtySDK::ProtoHttpDestroy(proto);
        proto = 0;
    }
}

#undef recs
// From src/Online/0x00490C50_HttpManager_QueueRequest.cpp
// FUNCTION: 0x00490C50
void HttpManager::QueueRequest(void* request)
{
    int query[7];
    char headers[28];
    Online::HttpRecord rec;
    Online::HttpRequest* req = (Online::HttpRequest*)request;
    rec.unk00 = req->flag0;
    rec.unk04 = req->unk4;
    req->BuildHeaders(headers);
    req->BuildQueryString(query);
    if (!IsQueued(&rec)) {
        queue.push_back(&rec);
    }
}

// From src/Online/0x00490D10_HttpManager_QueueResponse.cpp
// FUNCTION: 0x00490D10
void HttpManager::QueueResponse(void* body, int length)
{
    ECBase::ECString text((const char*)body, length);
    std::wstring tmp;
    OnlineRec24 rec;
    rec.a = field48;
    tmp = *(std::wstring*)&text;
    rec.b = GetResponseStatusCode();
    records.push_back(rec);
}

// From src/Online/0x00490DE0_HttpManager_UpdateDownload.cpp
// FUNCTION: 0x00490DE0
void HttpManager::UpdateDownload()
{
    if (unk50 == 1) {
        std::wstring label(name);
        std::wstring text;
        DirtySDK::ProtoHttpUpdate(proto);
        char recv[0x400];
        int n = DirtySDK::ProtoHttpRecv(proto, recv, 1, 0x400);
        while (n > 0) {
            char* dst;
            if (unk4c == 0) {
                dst = (char*)operator_new(n + 1);
                memset(dst, 0, n + 1);
                strncpy(dst, recv, n);
            } else {
                dst = (char*)operator_new(unk8 + n + 1);
                memset(dst, 0, unk8 + n + 1);
                strncpy(dst, (char*)unk4c, unk8);
                strncat(dst + unk8, recv, n);
                if (unk4c != 0) {
                    operator_delete((void*)unk4c);
                    unk4c = 0;
                }
            }
            unk8 += n;
            wchar_t* labelText = label.storage.ptr;
            unk4c = (int)dst;
            if (label.capacity < 8) {
                labelText = label.storage.buf;
            }
            ECBase::ECString::Format(&text, (unsigned short*)L"%s: http response - length(%d)\n", labelText, n);
            Stub::NoOp(0, text.FUN_004C3AE0().c_str());
            Stub::NoOp(0, recv);
            n = DirtySDK::ProtoHttpRecv(proto, recv, 1, 0x400);
        }
        if (n < 0 && n != -3) {
            int elapsed = (int)(GetTickCount() - tick);
            wchar_t* labelText = label.storage.ptr;
            if (label.capacity < 8) {
                labelText = label.storage.buf;
            }
            ECBase::ECString::Format(&text, (unsigned short*)L"%s: download complete (%d bytes)", labelText, unk8);
            Stub::NoOp(0, text.FUN_004C3AE0().c_str());
            wchar_t* labelText2 = label.storage.ptr;
            if (label.capacity < 8) {
                labelText2 = label.storage.buf;
            }
            int bytes = unk8;
            float secs = (float)elapsed;
            ECBase::ECString::Format(&text, (unsigned short*)L"%s: download time: %d bytes in %.2f seconds (%.3f k/sec)",
                                     labelText2, bytes, (double)secs / 1000.0,
                                     ((double)bytes * 1000.0) / ((double)secs * 1024.0));
            Stub::NoOp(0, text.FUN_004C3AE0().c_str());
            QueueResponse((void*)unk4c, unk8);
            unk8 = 0;
            unk10[1] = 0;
            unk10[3] = 0;
            unk10[2] = 0;
            if (unk10[0] != 0) {
                operator_delete((void*)unk10[0]);
                unk10[0] = 0;
            }
            unk4 = 0;
            tick = 0;
            if (unk4c != 0) {
                operator_delete((void*)unk4c);
                unk4c = 0;
            }
            unk50 = 0;
        }
    }
}

#define recs (*(ECBase::ECDynArray<OnlineRec40A>*)&queue)
// From src/Online/0x00491180_HttpManager_Update.cpp
// FUNCTION: 0x00491180
void HttpManager::Update() {
    if (proto == 0) return;
    if (unk50 != 0) {
        if (unk50 == 1) { UpdateDownload(); return; }
        if (unk50 == 2) { UpdateUpload(); }
        return;
    }
    if (recs.size() > 0) {
        InitiateRequest(recs[0]);
        recs.erase(0);
    }
}
