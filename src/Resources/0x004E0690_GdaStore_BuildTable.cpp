#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// M2DA.h carries its own VC8 container and string layouts.
#include <utility>
namespace M2DAContainers { using ::std::pair; }
#define std M2DAContainers
#define ECString M2DAStringLayout
#include "M2DA.h"  // verified class header (tools/adopt.py)
#undef ECString
#undef std
namespace std {
template<class K, class V> class map { public: int pad0[3]; V& operator[](const K&); };
}
class String : public M2DAContainers::wstring { public: String ToLowerAscii(); };
class GdaStore { public: int pad0[5]; std::map<unsigned int, M2DA*> nameMap; int pad1[2]; C2DASource** tableSlots; int tableSlotCount; void BuildTable(void*, void*, int); };
extern const wchar_t DAT_00adee0c[];
// FUNCTION: 0x004E0690
void GdaStore::BuildTable(void* worksheetName, void* filePrefix, int slot) {
 M2DAContainers::wstring* prefix;
 M2DA* m = new M2DA(*(prefix = (M2DAContainers::wstring*)filePrefix));
 int r = m->AddMatchingParts((ECBase::ECList<ECBase::M2DAStringLayout>*)slot, false);
 if (r < 0) { if (m) { delete m; return; } }
 else {
  typedef String (ECBase::ECString::*TrimFunction)(void*);
  TrimFunction trim = reinterpret_cast<TrimFunction>(&ECBase::ECString::Trim);
  filePrefix = (void*)((ECBase::ECString&)(((ECBase::ECString*)prefix)->*trim)((void*)DAT_00adee0c).ToLowerAscii()).Crc32();
  tableSlots[(int)worksheetName] = (C2DASource*)m;
  nameMap[*(unsigned int*)&filePrefix] = m;
 }
}
