#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
class String { public: ECBase::ECString ToLowerAscii(); };



class SoundManager { public: static SoundManager* Get(); void StopByPath(ECBase::ECString*); };
extern CRules* g_rules;
extern const wchar_t DAT_00adee0c[];
namespace GUI { class GUIManager { public: static void __stdcall StopGUISound(int row, ECBase::ECString* column); }; }
#pragma strict_gs_check(on)
// FUNCTION: 0x00522DC0
void __stdcall GUI::GUIManager::StopGUISound(int row, ECBase::ECString* column) {
 if (row < 0 || !g_rules) return;
 GdaStore* store = g_rules->gdaStore;
 if (!store) return;
 C2DASource* table = store->FindTable(0x98);
 if (!table) return;
 ECBase::ECString a;
 table->GetStringByRowId(row, ((ECBase::ECString*)&((String*)&((ECBase::ECString*)column)->Trim(DAT_00adee0c))->ToLowerAscii())->Crc32(), &a);
 if (a.size() == 0) {
  table->GetStringByRowId(0, ((ECBase::ECString*)&((String*)&((ECBase::ECString*)column)->Trim(DAT_00adee0c))->ToLowerAscii())->Crc32(), &a);
  if (a.size() == 0) return;
 }
 SoundManager::Get()->StopByPath(&a);
}

