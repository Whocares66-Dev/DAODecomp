#include <stdio.h>
#include <string.h>
class TagFieldOwner { public: int FUN_0041FC40(const char*); };
namespace DirtySDK { int TagFieldGetNumber(int,int); int TagFieldGetString(int,char*,int,const char*); }
struct Data { TagFieldOwner* owner; char text[512]; int salt; Data(TagFieldOwner*); };
struct Buffer16 { int v[4]; };
struct Buffer32 { int v[8]; };
struct Pair { unsigned addr; int len; };
__forceinline bool ReadString(int p, Buffer32& value) { if(p) { DirtySDK::TagFieldGetString(p,(char*)&value,32,""); return true; } ((char*)&value)[0]=0; return false; }
// Reads memcheck entries and combines the stored text with the salt.
// FUNCTION: 0x004229A0
Data::Data(TagFieldOwner* owner) {
 this->owner=owner; this->text[0]=0;
 int p=owner->FUN_0041FC40("salt");

 this->salt=p ? DirtySDK::TagFieldGetNumber(p,0):0;
 p=this->owner->FUN_0041FC40("type");
 int type=p ? DirtySDK::TagFieldGetNumber(p,0):0;
 int i=0;
 p=this->owner->FUN_0041FC40("memcheck.[]");
 if (!p) return;
 {
  int count=DirtySDK::TagFieldGetNumber(p,0);
  if (count>0) {
   Pair entries[32];
   Buffer32 addrkey, lenkey, value;
   for (;i<count;++i) {
    sprintf((char*)&addrkey,"memcheck.%d.addr",i);
    sprintf((char*)&lenkey,"memcheck.%d.len",i);
    p=this->owner->FUN_0041FC40((char*)&addrkey);
    if (ReadString(p,value)) sscanf((char*)&value,"0x%x",&entries[i].addr);
    else entries[i].addr=0;
    p=this->owner->FUN_0041FC40((char*)&lenkey);
    entries[i].len=p ? DirtySDK::TagFieldGetNumber(p,0):0;
   }
   if (!type) this->text[0]=0;
   unsigned n=0; Buffer16 buf={{0}};
   strncpy((char*)&buf,this->text,8);
   sscanf((char*)&buf,"%x",&n);
   n^=this->salt;
   sprintf((char*)&buf,"%08x",n);
   strncpy(this->text,(char*)&buf,8);
  }
 }
 return;
}
