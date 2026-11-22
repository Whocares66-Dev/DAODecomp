#include <new>
// Retain the game's out-of-line string operations on the verified standard layout.
#define wstring HeaderWideString
#include "ECBase/ECString.h"
#undef wstring
namespace std {
class wstring : public basic_string<wchar_t> {
public:
    char gsBuffer[0];
    wstring();
    ~wstring();
    wstring& operator=(const wstring&);
    wstring& operator=(const HeaderWideString&);
};
}
namespace ECBase { struct Achievement { char pad0[0xd4]; std::HeaderWideString text; char padF0[0x1e]; bool unk10E, unk10F; int unk110, unk114; char pad118[12]; }; template<class T> class ECDynArray { public: int unk0; T* begin; T* end; int cap; T* At(unsigned int); unsigned size() { return begin ? end-begin : 0; } }; }
namespace Gff4 { class BlockRef { public: void* a; int b,c; BlockRef* GetStructListField(BlockRef*,unsigned); BlockRef* GetStructListElement(BlockRef*,unsigned); BlockRef* GetStructFieldRef(BlockRef*,unsigned); unsigned GetListCount(); bool HasField(unsigned); unsigned char GetListElementByte(int); unsigned GetRawDword(unsigned,const std::wstring&); std::wstring GetStringById(unsigned,const std::wstring&); }; }
class OfferManager { public: void ClearSecondOffers(); };
class AchievementService { public: virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC(); virtual void f10(); virtual void Load(char*,unsigned); };
class Service { public: virtual void f0(); virtual void f4(); virtual void f8(); virtual void fC(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34(); virtual void f38(); virtual AchievementService* f3C(); };
Service* FUN_0041E250();
class OnlineFeatures { public: char pad0[0x6c3c]; std::HeaderWideString str6C3C; char pad6C58[0x6d1c-0x6c58]; OfferManager* offerMgr; char pad6D20[0x6ef0-0x6d20]; ECBase::ECDynArray<ECBase::Achievement> achievements; unsigned char LoadProfile(Gff4::BlockRef*,ECBase::ECString*,unsigned char); void ApplyAddInChanges(int); void* ImportLocalAchievementData(char*,int); };
// FUNCTION: 0x00480440
unsigned char OnlineFeatures::LoadProfile(Gff4::BlockRef* root, ECBase::ECString* name, unsigned char useDefault) {
 if (offerMgr) offerMgr->ClearSecondOffers();
 Gff4::BlockRef list;
 if (root->a && (root->GetStructListField(&list,0x6593), list.a)) {
  unsigned char found=0; std::wstring first;
  for (unsigned i=0;i<list.GetListCount();++i) {
   Gff4::BlockRef entry; list.GetStructListElement(&entry,i);
   if (entry.a) {
    std::wstring profile=entry.GetStringById(0x6594,std::wstring());
    if (!i) first=profile;
    if (((ECBase::ECString&)profile)==*name) {
     if (entry.HasField(0x6595) && FUN_0041E250() && FUN_0041E250()->f3C()) {
      Gff4::BlockRef data; entry.GetStructFieldRef(&data,0x6595);
      if (data.a) { unsigned n=data.GetListCount(); if(n > 0) { char* buf=(char*)::operator new(n); for(unsigned j=0;j<n;++j) buf[j]=data.GetListElementByte(j); FUN_0041E250()->f3C()->Load(buf,n); for(unsigned j=0;j<n;++j) buf[j]=data.GetListElementByte(j); ImportLocalAchievementData(buf,n); if (buf) ::operator delete(buf); } }
     }
     Gff4::BlockRef items; entry.GetStructListField(&items,0x6596);
     if(items.a) for(unsigned j=0;j<items.GetListCount();++j) { Gff4::BlockRef item; items.GetStructListElement(&item,j); if(item.a) { unsigned id=item.GetRawDword(0x6597,std::wstring()); if(id<400 && id<achievements.size()) { if(item.GetRawDword(0x6598,std::wstring())) achievements.At(id)->unk10F=1; if(item.GetRawDword(0x6599,std::wstring())) achievements.At(id)->unk10E=1; achievements.At(id)->unk114=item.GetRawDword(0x659a,std::wstring()); ((std::wstring&)achievements.At(id)->text)=item.GetStringById(0x659b,std::wstring()); } } }
     ((std::wstring&)str6C3C)=*name; found=true;
    }
    ApplyAddInChanges((int)&entry);
   }
  }
  if(found == 1) return 1;
  if(useDefault && first._Mysize) return LoadProfile(root,(ECBase::ECString*)&first,0);
 }
 return 0;
}



