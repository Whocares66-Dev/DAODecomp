namespace std {
class wstring { public: int pad0[7]; ~wstring(); };
template<class K, class V> class map { public: int pad0[3]; V& operator[](const K&); };
}
class String;
namespace ECBase { class ECString { public: std::wstring text; String Trim(const wchar_t* chars); unsigned int Crc32(); }; }
class String : public ECBase::ECString { public: String ToLowerAscii(); };
void* operator new(unsigned int size);
class M2DA { public: M2DA(const std::wstring&); virtual ~M2DA() {} int AddMatchingParts(void*, bool); int pad0[18]; };
class C2DASource;
class GdaStore { public: int pad0[5]; std::map<unsigned int, M2DA*> nameMap; int pad1[2]; C2DASource** tableSlots; int tableSlotCount; void BuildTable(void*, void*, int); };
extern const wchar_t DAT_00adee0c[];
// FUNCTION: 0x004E0690
void GdaStore::BuildTable(void* worksheetName, void* filePrefix, int slot) {
 std::wstring* prefix;
 M2DA* m = new M2DA(*(prefix = (std::wstring*)filePrefix));
 int r = m->AddMatchingParts((void*)slot, false);
 if (r < 0) { if (m) { delete m; return; } }
 else {
  filePrefix = (void*)((ECBase::ECString*)prefix)->Trim(DAT_00adee0c).ToLowerAscii().Crc32();
  tableSlots[(int)worksheetName] = (C2DASource*)m;
  nameMap[*(unsigned int*)&filePrefix] = m;
 }
}
