#include <windows.h>
#include "ECBase/ECString.h"
#define std RequestStd
#include "LockerDownloadRequest.h"
#undef std
#define std FileStd
#include "ECFileAccess/FileAccess.h"
#undef std
#define std StringStd
#include "ECBase/ECString.h"
#undef std
__forceinline const ECBase::ECString& AsString(const ECBase::ECString& s) { return s; }
namespace ECBase {
template<class T> class ECDynArray { public: int unk0; T* first; T* last; int unkC; bool empty() const { return !first || (int)((char*)last-(char*)first)/(int)sizeof(T) == 0; } T* At(unsigned); void RemoveAt(unsigned); };
}
class OnlineRec48;
namespace ECFileAccess { class Aliases { public: static Aliases* Get(); ECBase::ECString Path(const ECBase::ECString&); }; }
class ECResMan { public: ECBase::ECString GetExtensionForType(int*); };
class LocString { public: int resolved; unsigned stringId; ECBase::ECString text; int flags; LocString(unsigned); ECBase::ECString* GetText(); };
class Stub { public: static void NoOp(int, const char*); };
namespace DirtySDK { void* __cdecl LockerApiGetDirectory(void*); void __cdecl LockerApiStartDownload(void*, int); }
extern int DAT_00AF0450, DAT_00AF0454, DAT_00AF0440;
class LockerManager { public:
 int unk0; char pad4[0x1c]; void* unk20; char pad24[0x28ec-0x24]; int unk28ec, unk28f0, unk28f4; ECFileAccess::FileAccess* fileAccess28f8; char pad28fc[0x2914-0x28fc]; ECBase::ECDynArray<LockerDownloadRequest> list2914; char pad2924[8]; unsigned unk292c, unk2930;
 bool StartDownload();
};
// Keep the request in buffer storage so MSVC retains the original /GS local ordering.
class DownloadRequestStorage {
    char bytes[sizeof(LockerDownloadRequest)];
public:
    __forceinline DownloadRequestStorage(const LockerDownloadRequest& other) {
        ((LockerDownloadRequest*)bytes)->LockerDownloadRequest::LockerDownloadRequest(other);
    }
    __forceinline ~DownloadRequestStorage() { ((LockerDownloadRequest*)bytes)->~LockerDownloadRequest(); }
    __forceinline LockerDownloadRequest& get() { return *(LockerDownloadRequest*)bytes; }
};
class PathSeparator : public ECBase::ECString {
public:
    __forceinline PathSeparator(const char* s) : ECBase::ECString(s) {}
};
// FUNCTION: 0x00493280
bool LockerManager::StartDownload() {
 ++unk2930;
 if (unk2930 < unk292c) return false;
 unk2930 = 0;
 if (list2914.empty()) { unk0 = 0; return false; }
 DownloadRequestStorage requestStorage(*list2914.At(0));
 LockerDownloadRequest& request = requestStorage.get();
 char* dir = (char*)DirtySDK::LockerApiGetDirectory(unk20);
 if (!dir) { Stub::NoOp(0, "StartDownload() failed! No Directory"); return false; }
 if (request.state >= *(int*)(dir+0x60)) { ((ECBase::ECDynArray<OnlineRec48>*)&list2914)->RemoveAt(0); unk0=0; return false; }
 ECBase::ECString first((const ECBase::ECString&)request.first);
 ECBase::ECString second((const ECBase::ECString&)request.second);
 int type = request.unk3C;
 ECBase::ECString extension = ((ECResMan*)ECFileAccess::Aliases::Get())->GetExtensionForType(&type);
 ECBase::ECString path = second + PathSeparator("\\") + first + L"." + (const ECBase::ECString&)extension;
 unsigned disposition = DAT_00AF0450; if (request.flag44) disposition = DAT_00AF0454;
 fileAccess28f8 = new ECFileAccess::FileAccess((FileStd::wstring&)ECFileAccess::Aliases::Get()->Path(path), DAT_00AF0440, disposition, 2);
 if (!fileAccess28f8 || fileAccess28f8->handle == (void*)-1) {
 ECBase::ECString error(*LocString(0x5b699).GetText());
 Stub::NoOp(0,error.ToNarrow().c_str());
 if (fileAccess28f8) { delete fileAccess28f8; fileAccess28f8=0; }
 ((ECBase::ECDynArray<OnlineRec48>*)&list2914)->RemoveAt(0); unk0=0;
 return false;
 }

  unk0=3; unk28f0=*(int*)(dir+request.state*0x194+0x1ec); unk28f4=GetTickCount(); DirtySDK::LockerApiStartDownload(unk20,request.state);
  ECBase::ECString message, name; ((ECBase::ECString&)name).AssignUtf8(dir+request.state*0x194+0x70);
  ECBase::ECString::Format(&message,(unsigned short*)L"Downloading file: %s : %d/%d",name.c_str(),unk28ec,unk28f0);
  Stub::NoOp(0,((ECBase::ECString&)message).ToNarrow().c_str()); return true;
 }
