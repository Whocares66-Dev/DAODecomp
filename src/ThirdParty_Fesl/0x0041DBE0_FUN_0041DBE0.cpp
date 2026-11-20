namespace Fesl {
struct FeslDate_data { char pad0[4]; char field_0x4; char field_0x5; short field_0x6; char field_0x8; char field_0x9; char field_0xA; };
class FeslDateTime { public: FeslDate_data FeslDate_data; char* FUN_0041D730(int*); void vfunction4(char*, unsigned); };
}

int _snprintf(char*, unsigned, const char*, char*, int, int, int, int, int);
// Formats the date and time as a UTC string.
// FUNCTION: 0x0041DBE0
void Fesl::FeslDateTime::vfunction4(char* param_1, unsigned param_2) {
 int local_4 = (char)FeslDate_data.field_0x4;
 _snprintf(param_1,param_2,"%3s-%02d-%4d %02d:%02d:%02d UTC",FUN_0041D730(&local_4),(char)FeslDate_data.field_0x5,(int)FeslDate_data.field_0x6,(char)FeslDate_data.field_0x8,(char)FeslDate_data.field_0x9,(char)FeslDate_data.field_0xA);
}



