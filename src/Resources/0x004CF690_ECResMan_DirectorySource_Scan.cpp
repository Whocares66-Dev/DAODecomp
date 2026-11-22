#include <intrin.h>
extern unsigned DAT_00AF044C;
extern unsigned DAT_00AF0458;
namespace std {
class wstring {
public:
 wstring(); wstring(const wchar_t*); wstring(const wstring&); ~wstring();
 wstring& operator=(const wstring&); unsigned rfind(wchar_t);
 wstring operator+(const wstring&) const; wstring operator+(const wchar_t*) const;
 int unk0; wchar_t data[8]; unsigned size, capacity;
};
template<class T> class vector { public: void push_back(const T&); int unk0; T* first; T* last; T* end; };
template<class T> class list { public: struct iterator { iterator(); int a,b; bool valid; }; list(T); ~list(); T& front(iterator&); char pad[64]; };
template<class A, class B> struct pair { pair(); A first; B second; };
}
namespace ECBase {
class ECString : public std::wstring { public: bool PrefixEqualsNoCase(ECString*, unsigned); bool FUN_004C0F10(const ECString&, unsigned) const; ECString(const wchar_t* s):std::wstring(s) {} ECString() {} };
template<class T> class ECDynArray { public: static T s_default; int unk0; T* first; T* last; T* end; };
template<class T> class ECList : public std::list<T> { public: ECList(T x):std::list<T>(x) {} T& GetNext(typename std::list<T>::iterator&); };
}
struct FileInfo { ECBase::ECString name; int unk1C; int unk20, unk24, size; char directory; FileInfo():unk20(0),unk24(0),size(0),directory(0) {} FileInfo& operator=(const FileInfo& x) { name=x.name; unk20=x.unk20; unk24=x.unk24; size=x.size; directory=x.directory; return *this; } };
namespace ECFileAccess {
class FileAccess { public: virtual ~FileAccess(); FileAccess(std::wstring&, unsigned, unsigned, int); bool BeginDirectoryWatch(unsigned); void* handle; char pad[0x40]; };
bool __cdecl FindAllFiles(void*,void*,void*);
}
namespace ECResMan {
class ResourceSource { public: virtual ~ResourceSource(); virtual bool RequestRead(void*,unsigned,unsigned,bool)=0; virtual void* Find(void*); virtual bool Empty(bool,bool)=0; virtual bool Add(void*,unsigned)=0; bool Lock(bool); bool Unlock(); std::wstring name; char pad20[0x40]; unsigned priority; char pad64[5]; bool open; char pad6A[0x22]; };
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
       std::wstring path = name + item.name + L"\\";
       if (manager->AddSource((ECBase::ECString*)&path,1,(void*)priority,0,0,(void*)watchFlag,0)) { result = true; list94.push_back(path); }
      }
     } else if (item.name.FUN_004C0F10(ECBase::ECString(L".erf"),4) == true) {
      if (subfoldersFlag == 1) {
       std::wstring path = name + item.name;
       if (manager->AddSource((ECBase::ECString*)&path,3,(void*)priority,0,0,0,0)) { result = true; list94.push_back(path); }
      }
     } else if (item.name.FUN_004C0F10(ECBase::ECString(L".rim"),4) == true) {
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
    child90 = new ECFileAccess::FileAccess(folder,DAT_00AF044C,DAT_00AF0458,2);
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



