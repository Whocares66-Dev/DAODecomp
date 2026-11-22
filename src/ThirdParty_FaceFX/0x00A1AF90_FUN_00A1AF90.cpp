struct FxTicker { int unk0; int mode; __forceinline bool IsSaving() const { return mode==4 || mode==2 || mode==3; } FxTicker* FUN_00A0E350(void*); };
namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);

struct FxString { char* data; unsigned capacity; unsigned size; FxString() : data(0), capacity(0), size(0) {} ~FxString() { FxFree(data, capacity); data=0; size=0; capacity=0; } FxTicker* FUN_00A08E60(FxTicker*); };
struct Entry { FxString key; unsigned value; Entry() {} };
template<class T> struct FxArray { T* data; unsigned capacity; unsigned size; void FUN_00A15D40(const T&); };
}}
using namespace OC3Ent::Face;
class FaceFXRecordTable {
public:
 int unk0[4]; FxArray<Entry> buckets[2048];
 int CountNonZero() const;
 FxTicker* FUN_00A1AF90(FxTicker*);
};
// Serializes the populated record buckets through the supplied archive.
// FUNCTION: 0x00A1AF90
FxTicker* FaceFXRecordTable::FUN_00A1AF90(FxTicker* archive) {
 unsigned count=0;
 if (archive->IsSaving()) count=CountNonZero();
 archive->FUN_00A0E350(&count);
 if (archive->IsSaving()) {
  for (unsigned i=0; i<2048; ++i) {
   if (buckets[i].size) {
    archive->FUN_00A0E350(&i);
    FxArray<Entry>& bucket=buckets[i];
    unsigned size=bucket.size;
    archive->FUN_00A0E350(&size);
    Entry* p=bucket.data; Entry* end=p+bucket.size;
    for (;p!=end;++p) p->key.FUN_00A08E60(archive)->FUN_00A0E350(&p->value);
   }
  }
 } else if (archive->mode==0 || archive->mode==1) {
  for (unsigned i=0; i<count; ++i) {
   unsigned index=0; archive->FUN_00A0E350(&index);
   unsigned size=0; archive->FUN_00A0E350(&size);
   for (unsigned j=0;j<size;++j) {
    Entry entry;
    entry.key.FUN_00A08E60(archive)->FUN_00A0E350(&entry.value);
    buckets[index].FUN_00A15D40(entry);

   }
  }
 }
 if (archive->mode==0 || archive->mode==1) { unk0[0]=0; unk0[1]=0; unk0[2]=0; unk0[3]=0; }
 return archive;
}


