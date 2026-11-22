#pragma strict_gs_check(on)
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
class String : public std::wstring { public: ECBase::ECString ToLowerAscii(); };


 extern CRules* g_rules;
class SoundName; class SoundPlayParams;
class SoundManager { public: static SoundManager* Get(); bool PlayOneShot(SoundName*, void*, bool, SoundPlayParams*); };
namespace GUI { class GUIManager { public: static void __stdcall PlayGUISound(int, ECBase::ECString*); }; }
// FUNCTION: 0x00522C30
void __stdcall GUI::GUIManager::PlayGUISound(int row, ECBase::ECString* column) {
 if (row < 0 || !g_rules) return;
 GdaStore* store = g_rules->gdaStore;
 if (!store) return;
 C2DASource* table = store->FindTable(0x98);
 if (!table) return;
 ECBase::ECString sound;
 table->GetStringByRowId(row, ((String*)&column->Trim((void*)L" \t"))->ToLowerAscii().Crc32(), &sound);
 if (!sound.size()) table->GetStringByRowId(0, ((String*)&column->Trim((void*)L" \t"))->ToLowerAscii().Crc32(), &sound);
 if (sound.size()) SoundManager::Get()->PlayOneShot((SoundName*)&sound, 0, false, 0);
}
