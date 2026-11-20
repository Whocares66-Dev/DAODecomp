struct Record { unsigned value; unsigned char flag0, flag1; char pad6[2]; float first, second, third, fourth, fifth, sixth; };
struct Destination {
 char pad0[0x9f4]; unsigned value; unsigned char flag0, flag1; char pad9fa[2]; float first, second, third, fourth, fifth, sixth;
 void Copy(const Record& src);
};
// FUNCTION: 0x00935230
void Destination::Copy(const Record& src) {
 value=src.value; flag0=src.flag0; flag1=src.flag1;
 float saved = src.second; first=src.first; second=saved;
 saved=src.fourth; third=src.third; fourth=saved;
 saved=src.sixth; fifth=src.fifth; sixth=saved;
}
