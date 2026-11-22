// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#define _interlockedbittestandset _sdk_interlockedbittestandset
#define _interlockedbittestandreset _sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#define wstring FileAccessString
#include "ECFileAccess/FileAccess.h"
#undef wstring
#include "ECBase/ECString.h"
#include <hash_map>

// ResourceSource uses an independently declared VC8 wide-string specialization.
namespace std {
template<class T> struct ResourceTraits : char_traits<T> {};
typedef basic_string<wchar_t, ResourceTraits<wchar_t>, allocator<wchar_t> > ResourceString;
}
#define char_traits ResourceTraits
#define wstring ResourceString
#define ECString ResourceECString
#include "ECResMan/ResourceSource.h"
#undef ECString
#undef wstring
#undef char_traits
extern unsigned DAT_00AF044C;
extern unsigned DAT_00AF0458;
namespace ECBase {
template<class T> class ECDynArray { public: static T s_default; int unk0; T* first; T* last; T* end; };
}
struct FileInfo;
namespace std {
template<> class list<FileInfo> {
public:
 struct iterator { iterator(); int a,b; bool valid; };
 list(FileInfo);
 ~list();
private:
 char storage[64];
};
}
namespace ECBase {
template<class T> class ECList : public std::list<T> {
public:
 ECList(T value) : std::list<T>(value) {}
 T& front(typename std::list<T>::iterator&);
 T& GetNext(typename std::list<T>::iterator&);
};
}
namespace std {
// Separately compiled operations on the scan's wide-string values.
struct ScanTraits : char_traits<wchar_t> {};
template<> class basic_string<wchar_t, ScanTraits, allocator<wchar_t> > : public ECBase::ECString {
public:
 unsigned rfind(wchar_t);
 basic_string& operator=(const basic_string&);
};
typedef basic_string<wchar_t, ScanTraits, allocator<wchar_t> > ScanString;
}
struct FileInfo { std::ScanString name; char unk1C[4]; int unk20, unk24, size; char directory; char pad2D[3]; FileInfo():unk20(0),unk24(0),size(0),directory(0) {} FileInfo& operator=(const FileInfo& x) { name=x.name; unk20=x.unk20; unk24=x.unk24; size=x.size; directory=x.directory; return *this; } };
namespace ECFileAccess {
bool __cdecl FindAllFiles(void*,void*,void*);
}
namespace std {
struct ResourcePath : std::ResourceString {
 ResourcePath operator+(const std::ResourceString&) const;
 ResourcePath operator+(const wchar_t*) const;
};
}
struct Extension : std::ResourceString {
 Extension(const wchar_t* s) : std::ResourceString(s) {}
};
namespace ECResMan {
class ResMan { public: bool AddSource(ECBase::ECString*,unsigned,void*,void*,ResourceSource** volatile,void*,void*); bool RegisterRim(void*,void*,int,int); void NoOp_4(void*); };
ResMan* __cdecl Manager();
class DirectorySource : public ResourceSource { public: int unk8C; ECFileAccess::FileAccess* child90; std::vector<std::wstring> list94; std::wstring folder; unsigned char subfoldersFlag,watchFlag; bool Scan(ECBase::ECDynArray<ECBase::ECString>*); };
}
// FUNCTION: 0x004CF690
bool ECResMan::DirectorySource::Scan(ECBase::ECDynArray<ECBase::ECString>* skip)
{
 bool result = false;
 ResMan* manager = Manager();
 ECBase::ECList<FileInfo> files((FileInfo()));
 ECBase::ECList<FileInfo>::iterator it;
 FileInfo item;
 unsigned count = 0; if (skip) { count = skip->first == 0 ? 0 : skip->last - skip->first; }
 if (Lock(false)) {
  if (ECFileAccess::FindAllFiles(&folder, &files, 0)) {
   open = true;
   item = files.front(it);
   while (it.valid == 1) {
    bool skipped = false;
    if (count > 0) {
     unsigned dot = item.name.rfind(L'.');
     for (unsigned i=0; i<count && skipped == false; ++i) {
      ECBase::ECString* p;
      unsigned n = skip->first ? (unsigned)(skip->last - skip->first) : 0;
      if (i < n) { _ReadBarrier(); p = skip->first + i; }
      else p = &skip->s_default;
      skipped = item.name.PrefixEqualsNoCase(p, dot);
     }
    }
    if (!skipped) {
     if (item.directory == 1) {
      if (subfoldersFlag == 1) {
       std::ResourcePath path = ((const std::ResourcePath&)name) + (const std::ResourceString&)item.name + L"\\";
       if (manager->AddSource((ECBase::ECString*)&path,1,(void*)priority,0,0,(void*)watchFlag,0)) { result = true; list94.push_back((const std::wstring&)path); }
      }
     } else if (item.name.EndsWith((void*)&Extension(L".erf"),4) == true) {
      if (subfoldersFlag == 1) {
       std::ResourcePath path = ((const std::ResourcePath&)name) + (const std::ResourceString&)item.name;
       if (manager->AddSource((ECBase::ECString*)&path,3,(void*)priority,0,0,0,0)) { result = true; list94.push_back((const std::wstring&)path); }
      }
     } else if (item.name.EndsWith((void*)&Extension(L".rim"),4) == true) {
      if (subfoldersFlag == 1) { unsigned bytes = item.size;
       unsigned rank = priority;
       manager->RegisterRim(this,&item.name,rank,bytes); result = true; }
     } else {
      if (Add(&item.name,item.size)) result = true;
      manager->NoOp_4(&item.name);
     }
    }
    item = files.GetNext(it);
   }
   if (watchFlag) {
    child90 = new ECFileAccess::FileAccess((std::FileAccessString&)folder,DAT_00AF044C,DAT_00AF0458,2);
    if (child90) {
     if (child90->handle != (void*)-1) { result = true; child90->BeginDirectoryWatch(0x1000); }
     else { delete child90; child90 = 0; open = false; }
    } else open = false;
   }
  }
  Unlock();
 }
 return result;
}




