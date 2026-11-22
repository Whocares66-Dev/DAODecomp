#include <windows.h>
#include <wchar.h>
namespace std {
class wstring { public: int unk0; wchar_t buf[8]; unsigned size, capacity; wstring(const wchar_t*); wstring(const char*); __forceinline wstring(const wchar_t* s, int) { this->std::wstring::wstring(s); } __forceinline wstring(const char* s, int) { this->std::wstring::wstring(s); } ~wstring(); wstring& operator=(const wstring&); wstring operator+(const wstring&) const; wstring operator+(const wchar_t*) const; const wchar_t* c_str() const { const wchar_t* p = *(wchar_t* const*)buf; if (capacity < 8) p=buf; return p; } };
}
namespace ECBase { class ECString: public std::wstring { public: bool EqualsNoCase(const wchar_t*); }; }
namespace ECFileAccess { class Aliases { public: static Aliases* Get(); const std::wstring& Find(const std::wstring&); }; }
class AddInsManager { public: void FindAddInFolder(ECBase::ECString*, bool*, bool*, bool*); };
__forceinline std::wstring Wildcard() { return std::wstring("*",0); }
// FUNCTION: 0x005F0A90
void AddInsManager::FindAddInFolder(ECBase::ECString* name, bool* a, bool* b, bool* c) {
 *a=false; *b=false;
 std::wstring path = ECFileAccess::Aliases::Get()->Find(std::wstring(L"ADDINS",0)) + *name;
 *c=false;
 WIN32_FIND_DATAW data;
 HANDLE h=FindFirstFileW(path.c_str(), &data);
 if(h!=INVALID_HANDLE_VALUE) {
  DWORD error=0;
  while(error!=ERROR_NO_MORE_FILES) {
   if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && name->EqualsNoCase(data.cFileName)) {
    *a=true; FindClose(h);
    path=ECFileAccess::Aliases::Get()->Find(std::wstring(L"ADDINS",0)) + *name + L"\\" + std::wstring("*",0);
    h=FindFirstFileW(path.c_str(),&data); error=0;
    do { if(wcscmp(data.cFileName,L".") && wcscmp(data.cFileName,L"..")) { *b=true; FindClose(h); return; } if(!FindNextFileW(h,&data)) error=GetLastError(); } while(error!=ERROR_NO_MORE_FILES);
    FindClose(h); break;
   }
   if(!FindNextFileW(h,&data)) error=GetLastError();
  }
  FindClose(h);
 }
 path=ECFileAccess::Aliases::Get()->Find(std::wstring(L"BUILD_ADDINS",0)) + *name;
 h=FindFirstFileW(path.c_str(),&data);
 if(h!=INVALID_HANDLE_VALUE) { DWORD error=0; while(error!=ERROR_NO_MORE_FILES) {
  if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && name->EqualsNoCase(data.cFileName)) {
   *a=true; *c=true; FindClose(h);
   path=ECFileAccess::Aliases::Get()->Find(std::wstring(L"BUILD_ADDINS",0)) + *name + L"\\" + std::wstring("*",0);
   h=FindFirstFileW(path.c_str(),&data); error=0;
   do { if(wcscmp(data.cFileName,L".") && wcscmp(data.cFileName,L"..")) { *b=true; FindClose(h); return; } if(!FindNextFileW(h,&data)) error=GetLastError(); } while(error!=ERROR_NO_MORE_FILES);
   FindClose(h); break;
  }
  if(!FindNextFileW(h,&data)) error=GetLastError();
 } FindClose(h); }
}
