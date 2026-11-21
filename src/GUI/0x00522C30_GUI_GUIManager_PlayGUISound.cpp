namespace std { class wstring { public: wstring(); ~wstring(); wchar_t buf[8]; int extra; unsigned size; unsigned capacity; }; }
namespace ECBase { class ECString; }
class String : public std::wstring { public: ECBase::ECString ToLowerAscii(); };
namespace ECBase { class ECString : public String { public: String Trim(const wchar_t*); unsigned Crc32(); }; }
class C2DASource { public: virtual void unk0(); virtual void unk4(); virtual void unk8(); virtual void unkC(); virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C(); virtual void GetStringByRowId(int, unsigned, std::wstring*); };
class GdaStore { public: C2DASource* FindTable(unsigned); };
class CRules { public: int pad; GdaStore* gdaStore; }; extern CRules* g_rules;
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
 std::wstring sound;
 table->GetStringByRowId(row, column->Trim(L" \t").ToLowerAscii().Crc32(), &sound);
 if (!sound.size) table->GetStringByRowId(0, column->Trim(L" \t").ToLowerAscii().Crc32(), &sound);
 if (sound.size) SoundManager::Get()->PlayOneShot((SoundName*)&sound, 0, false, 0);
}

