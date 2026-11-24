#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "M2DA.h"  // verified class header (tools/adopt.py)
namespace std {
template<class K, class V> class map { public: int pad0[3]; V& operator[](const K&); };
}
class GdaStore { public: int pad0[5]; std::map<unsigned int, M2DA*> nameMap; int pad1[2]; C2DASource** tableSlots; int tableSlotCount; void BuildTable(void*, void*, int); };
extern const wchar_t DAT_00adee0c[];
// FUNCTION: 0x004E0690
void GdaStore::BuildTable(void* worksheetName, void* filePrefix, int slot) {
 ECBase::ECString* prefix;
 M2DA* m = new M2DA(*(prefix = (ECBase::ECString*)filePrefix));
 int r = m->AddMatchingParts((ECBase::ECList<ECBase::ECString>*)slot, false);
 if (r < 0) { if (m) { delete m; return; } }
 else {
  filePrefix = (void*)prefix->Trim(DAT_00adee0c).ToLowerAscii().Crc32();
  tableSlots[(int)worksheetName] = (C2DASource*)m;
  nameMap[*(unsigned int*)&filePrefix] = m;
 }
}
