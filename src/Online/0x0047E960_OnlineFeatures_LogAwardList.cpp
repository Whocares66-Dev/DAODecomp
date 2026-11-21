#include <windows.h>
void __cdecl operator_delete(void*);
namespace std {
class string {
public:
 int pad; union { char buf[16]; char* ptr; } storage; unsigned size, capacity;
 ~string() { if (capacity >= 16) operator_delete(storage.ptr); capacity=15; size=0; storage.buf[0]=0; }
};
class wstring {
public:
 int pad; union { wchar_t buf[8]; wchar_t* ptr; } storage; unsigned size, capacity;
 wstring(); wstring(const char*); ~wstring();
 string FUN_004C3AE0();
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
 ECString(const char*);
 static void __cdecl Format(void*, unsigned short*, ...);
};
}
class AwardEntry { public:
 virtual void vf00(); virtual const char* GetName(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual bool IsOffline(); virtual int GetValue(); virtual unsigned char GetCountOf();
};
class AwardList { public: virtual void vf00(); virtual int GetCount(); virtual void vf08(); virtual AwardEntry* GetAt(int); };
class OnlineFeatures { public: void LogAwardList(void*); };
// FUNCTION: 0x0047E960
void OnlineFeatures::LogAwardList(void* awardList) {
 if (!awardList) return;
 AwardList* list = (AwardList*)awardList;
 int i = 0;
 if (list->GetCount() > 0) do {
  { AwardEntry* e = list->GetAt(i);
  std::wstring name(e->GetName());
  std::wstring line;
  if (e->IsOffline()) {
   const wchar_t* p = name.capacity >= 8 ? name.storage.ptr : name.storage.buf;
   ECBase::ECString::Format(&line, (unsigned short*)L"Offline %s = %d (count %d)", p, e->GetCountOf(), e->GetValue());
   line.FUN_004C3AE0();
  } else {
   const wchar_t* p = name.capacity >= 8 ? name.storage.ptr : name.storage.buf;
   ECBase::ECString::Format(&line, (unsigned short*)L"Online %s = %d (count %d)", p, e->GetCountOf(), e->GetValue());
   line.FUN_004C3AE0();
  }
  }
  ++i;
 } while (i < list->GetCount());
}




