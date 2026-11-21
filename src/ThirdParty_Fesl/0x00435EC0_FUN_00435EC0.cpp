struct TagField { unsigned GetDword_0x20(); };
struct Item { int data[36]; };
struct CountryList { TagField* field; int unk4; int number; CountryList* FUN_00421930(TagField*); };
struct FeslObject { int unk0, unk4; char FUN_00425C30(Item*); };
struct Vec;
struct FeslVectorData;
struct VectorRef { int unk0; };
void __fastcall FUN_00435990(VectorRef*, void*, int);
void __fastcall FUN_004359F0(VectorRef*, void*, Item*);

typedef void (__thiscall *Callback)(void*, int);
struct Scheduler { int unk0; };
void __fastcall FUN_00438090(Scheduler*, void*, Callback, int);
void __fastcall FUN_00432000(void*, void*, int);
void __fastcall FUN_00431FE0(void*, void*, int);
int FUN_0041E7E0(int,int,int);
struct Record { int unk0; VectorRef vec; };
struct Target { char pad0[0x30]; Scheduler list; char pad34[60]; Scheduler* other; char pad74[8]; Record** inner; };
struct Fn { int unk0; Target* target; void FUN_00435EC0(TagField*, int); };
// Collects country records and dispatches the result or error.
// FUNCTION: 0x00435EC0
void Fn::FUN_00435EC0(TagField* field, int unused) {

 if (!field->GetDword_0x20()) {
  CountryList list;
  Item item;
  list.FUN_00421930(field);
  int count=0;
  while (((FeslObject*)&list)->FUN_00425C30(&item)) ++count;
  Record* record=*target->inner;
  ((void (__thiscall *)(VectorRef*, int))FUN_00435990)(&record->vec, count);
  list.unk4=0;
  while (((FeslObject*)&list)->FUN_00425C30(&item)) ((void (__thiscall *)(VectorRef*, Item*))FUN_004359F0)(&record->vec, &item);
  ((void (__thiscall *)(Scheduler*, Callback, int))FUN_00438090)(target->other ? target->other : &target->list, (Callback)FUN_00432000, (int)record);
 } else {
  Target* t=target;
  unsigned error=field->GetDword_0x20();
  if (error==0xa0 || error==0xa3) FUN_0041E7E0(0x41434354,0x45525252,error);
  ((void (__thiscall *)(Scheduler*, Callback, int))FUN_00438090)(t->other ? t->other : &t->list, (Callback)FUN_00431FE0, error);
 }
}




