bool __fastcall FUN_009C0C00(int year);
struct DateData {
 char pad[0x30];
 __int64 unk30; int unk38, unk3C, unk40, unk44; __int64 unk48; int unk50, unk54, unk58, unk5C;
 void FUN_009C0D50();
};
// Adjusts the date fields after subtracting the offset.
// FUNCTION: 0x009C0D50
void DateData::FUN_009C0D50() {
 int ms = unk50 - unk5C;
 int year = unk54;
 union { __int64 q; struct { int lo, hi; } parts; } value; value.q = unk48 - unk5C;
 *(int*)&unk30 = value.parts.lo;
 unk38 = ms;
 *((int*)&unk30 + 1) = value.parts.hi;
 int day = unk58;
 unk40 = day;
 unk3C = year;
 if (ms >= 86400000 || ms < 0) {
  int delta = (ms + 864000000) / 86400000 - 10;
  day += delta;
  unk38 = ms - delta * 86400000;
  unk40 = day;
  int days = 365 + (FUN_009C0C00(year) != 0);
  if (day >= days) { unk40 = day - days; unk3C = year + 1; }
  else if (day < 0) { unk3C = year - 1; unk40 = day + FUN_009C0C00(year - 1); }
 }
}


