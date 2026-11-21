namespace std { class wstring { public: wstring(); ~wstring(); wchar_t* ptr; unsigned size; unsigned capacity; wchar_t buf[8]; }; }
namespace ECBase { class ECString { public: std::wstring Trim(const void* chars); unsigned Crc32(); }; }
class String { public: std::wstring ToLowerAscii(); };
class C2DASource { public: virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void GetStringByRowId(int row, unsigned crc, std::wstring* out); };
class GdaStore { public: C2DASource* FindTable(unsigned); };
class CRules { public: int unk0; GdaStore* gdaStore; };
class SoundManager { public: static SoundManager* Get(); void StopByPath(std::wstring*); };
extern CRules* g_rules;
extern int DAT_00adee0c;
namespace GUI { class GUIManager { public: static void __stdcall StopGUISound(int row, std::wstring* column); }; }
// FUNCTION: 0x00522DC0
void __stdcall GUI::GUIManager::StopGUISound(int row, std::wstring* column) {
 if (row < 0 || !g_rules) return;
 GdaStore* store = g_rules->gdaStore;
 if (!store) return;
 C2DASource* table = store->FindTable(0x98);
 if (!table) return;
 std::wstring a;
 table->GetStringByRowId(row, ((ECBase::ECString*)&((String*)&((ECBase::ECString*)column)->Trim(&DAT_00adee0c))->ToLowerAscii())->Crc32(), &a);
 if (*(int*)&a.buf[4] == 0) {
  table->GetStringByRowId(0, ((ECBase::ECString*)&((String*)&((ECBase::ECString*)column)->Trim(&DAT_00adee0c))->ToLowerAscii())->Crc32(), &a);
  if (*(int*)&a.buf[4] == 0) return;
 }
 SoundManager::Get()->StopByPath(&a);
}

