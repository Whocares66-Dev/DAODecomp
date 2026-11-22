#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {

template<class T> class ECDynArray { public: int unk00; T* begin; T* end; };
}
namespace SmartData {
class NoMemberLookup {}; class IndexedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
extern int g_nullAttribute;
template<class T, class L, class S, class N> class Attribute {
public:
 int unk00[3]; T value;
 T* Get();
 void* FindMember(volatile unsigned int index);
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> StringAttribute;
// FUNCTION: 0x005DFF60
template<> void* SmartData::Attribute<ECBase::ECDynArray<StringAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(volatile unsigned int index)
{
 ECBase::ECDynArray<StringAttribute>* p = Get();
 StringAttribute* b=p->begin;
 if (b) {
   int bytes=(char*)p->end-(char*)b;
   unsigned i=index;
   unsigned n=(unsigned)(bytes/40);
   if (i<n) { if (!(i<n)) _invalid_parameter_noinfo(); return ((StringAttribute* volatile&)p->begin)+i; }
 }
 return &SmartData::g_nullAttribute;
}



