struct Table { int count; };
void __fastcall FUN_00926390(Table**);
void __fastcall FUN_009808A0(int*);
class GMemory { public: static void __stdcall Free(void*); };
struct HashTable {
 Table* table;
 void FUN_0099BC40(int**);
 void FUN_0099B8E0(int***);
 void* FUN_0099CF70(int**, int);
 ~HashTable() { FUN_00926390(&table); }
 void operator delete(void* p) { GMemory::Free(p); }
};
struct GASObject {
 char pad0[0x18]; HashTable* unk18;
 bool FUN_0099D320(unsigned char* arg, int** key);
};
// Removes a key from the object's table and frees an empty table.
// FUNCTION: 0x0099D320
bool GASObject::FUN_0099D320(unsigned char* arg, int** key) {
 if (unk18) {
  unsigned char* original = arg;
  int** saved = key;
  union { bool flag; int word; } mode; mode.flag = arg[4] > 6;
  if (unk18->FUN_0099CF70(saved, mode.word)) {
   HashTable* table = unk18;
   if (original[4] > 6) table->FUN_0099BC40(saved);
   else {

    int** temp;
    if (!(*saved)[2]) { temp = saved; FUN_009808A0(*saved); } else temp = saved;
    table->FUN_0099B8E0(&temp);
   }
   table = unk18;
   if (!table->table || !table->table->count) {
    delete unk18;
    unk18 = 0;
   }
   return true;
  }
 }
 return false;
}





