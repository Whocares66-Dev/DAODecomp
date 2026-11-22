#include <windows.h>
void __cdecl operator_delete(void*);
namespace std {
struct string { int pad; union { char buf[16]; char* ptr; }; unsigned size; unsigned cap; ~string() throw() { if (cap >= 16) operator_delete(ptr); cap=15; size=0; buf[0]=0; } const char* c_str() const { return cap >= 16 ? ptr : buf; } };
struct wstring { int pad; wchar_t buf[8]; unsigned size; unsigned cap; wstring(); ~wstring(); wstring& operator=(const wstring&); wstring& append(const wstring&); unsigned length() const {return size;} string FUN_004C3AE0(); };
}
namespace ECBase { class ECString { public: static void __cdecl Format(void*, const wchar_t*, ...); }; }
namespace Stub { void NoOp(int, const char*); }
struct ProtoHttpRef; namespace DirtySDK { int ProtoHttpPost(ProtoHttpRef*,const char*,const char*,int,int) throw(); int ProtoHttpGet(ProtoHttpRef*,const char*,int) throw(); int ProtoHttpControl(ProtoHttpRef*,int,int,int,const char*) throw(); }
class OnlineFeatures { public: std::wstring GetResultText(int); };
class EclipseGame { public: static EclipseGame* Get(); OnlineFeatures* GetOnlineFeatures(); };
struct HttpRequest { unsigned char isPost; int type; std::wstring body; std::wstring url; };
class HttpManager { public: ProtoHttpRef* proto; char pad4[0x44]; int field48; int unk4c; int unk50; int InitiateRequest(HttpRequest*); };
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




