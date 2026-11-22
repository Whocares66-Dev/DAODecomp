#include <windows.h>
#include <string.h>
void __cdecl operator_delete(void*);
__declspec(nothrow) void __cdecl operator delete(void*);
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
struct string { int pad; union { char buf[16]; char* ptr; }; unsigned size, cap; ~string() throw() { if(cap>=16) operator delete(ptr); cap=15; size=0; buf[0]=0; } const char* c_str() const { return cap>=16?ptr:buf; } };
struct wstring { int hdr; union { wchar_t* ptr; wchar_t buf[8]; } storage; unsigned size, capacity; wstring(); wstring(const char*); ~wstring(); void operator=(const wstring&); wstring& append(const wstring&); unsigned length() const {return size;} wstring substr(unsigned,unsigned) const; const wchar_t* c_str() const {return capacity>=8?storage.ptr:storage.buf;} string FUN_004C3AE0(); int* FUN_004C3AE0(void*); };
template<class T> struct vector { int unk0; T* first; T* last; T* end; vector(unsigned); ~vector(); void _Tidy() throw(); void _Tidy(unsigned char) throw(); void push_back(void*); void push_back(const T&); unsigned size() const {return first==0?0:(unsigned)(last-first);} void erase(unsigned);  };
}
namespace ECBase {
class ECString { public: char data[0x1c]; ECString(const char* s,unsigned n); ~ECString(); void Assign(const char*,unsigned); bool operator==(const ECString&); int Find(const wchar_t*,int); static void __cdecl Format(void*,const wchar_t*,...); static void __cdecl Format(void*,unsigned short*,...); };
struct OnlineRec40A { char unk0; char pad1[3]; int unk4; ECString unk8,unk24; };
template<class T> class ECDynArray { public: virtual void unk0(); T* first; T* last; T* end; unsigned size() const {return first==0?0:(unsigned)(last-first);} __forceinline T& ElementAt(unsigned n) {if(!(n<size())) _invalid_parameter_noinfo(); return *(first+n);} __forceinline T& operator[](unsigned n); };
}
extern ECBase::OnlineRec40A g_emptyOnlineRec40A;
template<class T> __forceinline T& ECBase::ECDynArray<T>::operator[](unsigned n) {if(n<size()) return ElementAt(n); return g_emptyOnlineRec40A;}
struct OnlineRec40A { int data[16]; };
namespace ECBase { template<> class ECDynArray< ::OnlineRec40A> : public std::vector< ::OnlineRec40A> { public: ECDynArray(unsigned n):std::vector< ::OnlineRec40A>(n) {} void* operator[](unsigned); }; }
struct OnlineRec24 { int a,b; };
namespace std {
template<> struct vector<OnlineRec24> {
 int unk0; OnlineRec24* first; OnlineRec24* last; OnlineRec24* end;
 vector(unsigned); ~vector() { _Tidy(); }
 void _Tidy(); void push_back(const OnlineRec24&);
};
}
struct ProtoHttpRef;
struct HttpRequest { unsigned char isPost; int type; std::wstring body,url; };
class HttpManager { public:
 ProtoHttpRef* proto; int unk4,unk8; DWORD tick; union {int unk10[4]; struct {char* data; int total,sent,unk1c;};}; int field20; unsigned char flag24,flag25; char name[32]; char pad46[2]; int field48,unk4c; union {int unk50; int state;}; std::vector<OnlineRec40A> queue; std::vector<OnlineRec24> records;
 void Abort(); void CreateSession(); int GetResponseStatusCode(); bool IsQueued(void*); int InitiateRequest(HttpRequest*); int InitiateRequest(void*); static int __stdcall CheckDone(void*,void*); int CheckDone(HttpManager*,const char*); void UpdateUpload(); ~HttpManager(); HttpManager(); void Shutdown(); void QueueRequest(void*); void QueueResponse(void*,int); void UpdateDownload(); void Update();
};
