extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern const double DAT_00ADE210;
class EntryLess {};
struct ThreatEntry { unsigned int id; float base; float prox; };
namespace std { template<class T> struct vector { int unk0; T* first; T* last; T* end; __forceinline unsigned int size() const { return first == 0 ? 0 : last - first; } }; }
class ThreatTable {
public:
 std::vector<ThreatEntry> entries;
 static ThreatEntry s_outOfRangeEntry;
 void Resize(int); ThreatEntry* GetEntry(unsigned int); int FindEntryIndex(unsigned int); ThreatEntry* GetLastEntry(); void RemoveAt(unsigned int); void Sort(const EntryLess&);
 void ForScript_UpdateThreatTable(unsigned int, float);
};
// FUNCTION: 0x00741D80
void ThreatTable::ForScript_UpdateThreatTable(unsigned int objectId, float value) {
 unsigned int count = entries.size();
 int idx = FindEntryIndex(objectId);
 ThreatEntry* __restrict p;
 double clamped;
 if (idx != -1) {
  if ((unsigned int)idx < entries.size()) p = *(ThreatEntry* volatile*)&entries.first + idx; else p = &s_outOfRangeEntry;
  value = p->base + value;
  value = value < DAT_00ADE210 ? 0.0 : value;
  clamped = value;
  _ReadWriteBarrier();
 } else {
  if (count == 5) { ThreatEntry* e = GetEntry(4); float total = e->prox + e->base; if (value < total) return; }
  Resize(entries.size() + 1);
  p = GetLastEntry(); p->id = objectId;
  value = value < DAT_00ADE210 ? 0.0 : value;
  clamped = value;
 }
 p->base = (float)clamped;
 *((unsigned char*)&value) = 0;
 Sort(*(const EntryLess*)&value);
 if (count > 5) RemoveAt(count - 1);
}

