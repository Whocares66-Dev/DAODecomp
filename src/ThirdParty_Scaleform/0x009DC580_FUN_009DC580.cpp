struct Entry { int pad0[5]; int key; int pad18[4]; };
struct FUN_009DC040_Arg { int unk0; int unk4; };
int FUN_009DC040(FUN_009DC040_Arg*, const int&, Entry* const volatile&);
struct FUN_009DBEF0_t {
 Entry* base; int unk4,unk8,count; int unk10,unk14; unsigned char flag18,flag19;
 void* Find(int);
 void FUN_009DC4E0(int, Entry*);
 Entry* FUN_009DC580(Entry* volatile param);
};
// Generates an unused key, inserts the supplied entry, and returns its array slot.
// FUNCTION: 0x009DC580
Entry* FUN_009DBEF0_t::FUN_009DC580(Entry* volatile param) {
 flag18=0; flag19=0;
 int key;
 do { key=++count; } while(Find(key));
 Entry* temp=param;
 temp->key=key;
 int result=FUN_009DC040((FUN_009DC040_Arg*)this,temp->key,param);
 FUN_009DC4E0(result,temp);
 return base+result;
}
