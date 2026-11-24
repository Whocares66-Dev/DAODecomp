void __cdecl operator delete(void*) throw();
#include <xstring>
namespace std {
template<> inline basic_string<char>::~basic_string() {
 if (_Myres >= 16) ::operator delete(_Bx._Ptr);
 _Myres = 15;
 _Mysize = 0;
 _Bx._Buf[0] = 0;
}
}
#include "ECBase/ECString.h"
// The game supplies a wide-string constructor that accepts the award's narrow name.
struct AwardNameTraits : std::char_traits<wchar_t> {};
namespace std {
template<> class basic_string<wchar_t, AwardNameTraits> : public wstring {
public:
 explicit basic_string(const char*);
};
}
class AwardEntry { public:
 virtual void vf00(); virtual const char* GetName(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual bool IsOffline(); virtual int GetValue(); virtual unsigned char GetCountOf();
};
class AwardList { public: virtual void vf00(); virtual int GetCount(); virtual void vf08(); virtual AwardEntry* GetAt(int); };
class OnlineFeatures { public: void LogAwardList(void*); };
#pragma strict_gs_check(on)
// FUNCTION: 0x0047E960
void OnlineFeatures::LogAwardList(void* awardList) {
 if (!awardList) return;
 AwardList* list = (AwardList*)awardList;
 int i = 0;
 if (list->GetCount() > 0) do {
  { AwardEntry* e = list->GetAt(i);
  std::basic_string<wchar_t, AwardNameTraits> name(e->GetName());
  ECBase::ECString line;
  if (e->IsOffline()) {
   const wchar_t* p = name.c_str();
   ECBase::ECString::Format(&line, (unsigned short*)L"Offline %s = %d (count %d)", p, e->GetCountOf(), e->GetValue());
   line.ToNarrow();
  } else {
   const wchar_t* p = name.c_str();
   ECBase::ECString::Format(&line, (unsigned short*)L"Online %s = %d (count %d)", p, e->GetCountOf(), e->GetValue());
   line.ToNarrow();
  }
#pragma inline_depth(0)
  }
#pragma inline_depth(255)
  ++i;
 } while (i < list->GetCount());
}
