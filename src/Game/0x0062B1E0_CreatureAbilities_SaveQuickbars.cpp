#include "ECBase/ECString.h"
#include <xstring>
namespace std { template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > : public _String_val<wchar_t, allocator<wchar_t> > {
public:
 int pad[6];
 basic_string(const char*);
 basic_string(const basic_string&);
 ~basic_string();
}; }
#include <map>
#include <string>
#include "ResRef.h"
// The entry header describes the same VC8 string storage under an opaque name.
#define wstring QuickslotWString
#include "QuickslotEntry.h"
#undef wstring

namespace SmartData { struct Attribute { int pad[4]; int Get(); }; }
#include "Stub.h"
template<class K, class V> class Map {
public:
 std::map<K,V> map;
 K defaultKey; V defaultValue;
 struct Iterator { typename std::map<K,V>::const_iterator it; bool valid; };
 __forceinline Iterator Begin() const { Iterator c; if(map.empty()) c.valid=false; else { c.it=map.begin(); c.valid=true; } return c; }
 __forceinline const V& Value(const Iterator& c) const { if(c.valid) return c.it->second; return defaultValue; }
 __forceinline const K& Key(const Iterator& c) const { if(c.valid) return c.it->first; return defaultKey; }
 __forceinline void Next(Iterator& c) const { if(c.valid) { ++c.it; if(c.it==map.end()) c.valid=false; } }
};
namespace Gff4 { struct BlockRef {
 void* a; void* b; void* c;
 BlockRef* GetStructListField(BlockRef*,unsigned);
 void ResizeList(unsigned);
 void* GetStructListElement(void*,unsigned);
 void SetUInt32(unsigned,void*);
 void SetStringById(unsigned,const ECBase::ECString&);
 bool HasField(unsigned);
 void SetInt8(unsigned,char*);
}; }
extern unsigned g_quickbarFieldIds[5];
class CreatureAbilities { public:
 int pad0[0x30/4]; SmartData::Attribute autoLevelUp;
 int pad1[(0x14c-0x40)/4]; Map<int,QuickslotEntry*> quickbars[5]; int activeQuickbar;
 void SaveQuickbars(Gff4::BlockRef*);
 ECBase::ECString GetModuleListWithCurrent();
 ECBase::ECString GetModuleOverrideListWithCurrent();
};
// FUNCTION: 0x0062B1E0
void CreatureAbilities::SaveQuickbars(Gff4::BlockRef* saveStruct) {
 for(unsigned i=0;i<5;++i) {
  Map<int,QuickslotEntry*>& bar=quickbars[i];
  Gff4::BlockRef list;
  saveStruct->GetStructListField(&list,g_quickbarFieldIds[i]);
  if(list.a) {
   list.ResizeList(bar.map.size());
   unsigned idx=0;
   Map<int,QuickslotEntry*>::Iterator cursor=bar.Begin();
   while(cursor.valid) {
    QuickslotEntry* entry=bar.Value(cursor);
    if(entry) {
     Gff4::BlockRef item; list.GetStructListElement(&item,idx);
     item.SetUInt32(0x3fb7,&entry->unk0);
     item.SetStringById(0x3fb8,reinterpret_cast<const ECBase::ECString&>(entry->name));
     if(item.HasField(0x3fbf)) item.SetStringById(0x3fbf,ECBase::ECString(reinterpret_cast<ResRef&>(entry->resRef).ToCString()));
     if(item.HasField(0x3fcb)) { char key=(char)bar.Key(cursor); item.SetInt8(0x3fcb,&key); }
    }
    bar.Next(cursor); ++idx;
   }
  }
 }
 if(saveStruct->HasField(0x3fbd)) { int active=activeQuickbar; saveStruct->SetUInt32(0x3fbd,&active); }
 if(saveStruct->HasField(0x3fbe)) { char c=((Stub*)this)->GetByte_0xC(); saveStruct->SetInt8(0x3fbe,&c); }
 if(saveStruct->HasField(0x3fc9)) { char c=(char)autoLevelUp.Get(); saveStruct->SetInt8(0x3fc9,&c); }
 if(saveStruct->HasField(0x3fd3)) saveStruct->SetStringById(0x3fd3,GetModuleListWithCurrent());
 if(saveStruct->HasField(0x3fd4)) saveStruct->SetStringById(0x3fd4,GetModuleOverrideListWithCurrent());
}
