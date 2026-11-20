int __fastcall FUN_0041D510(char*, void*, int);
__forceinline int SetMonth(char* p, unsigned month) { if (month-1<=11) {p[4]=(char)month; return 0;} return -2; }
__forceinline int SetYear(char* p, short year) { if(year>=1900) {*(short*)(p+6)=year; return 0;} return -4; }
__forceinline int SetHour(char* p, unsigned char hour) { if(hour<=24) {p[8]=hour; return 0;} return -5; }
__forceinline int SetMinute(char* p, unsigned char minute) { if(minute<=59) {p[9]=minute; return 0;} return -6; }
__forceinline int SetSecond(char* p, unsigned char second) { if(second<=59) {p[10]=second; return 0;} return -7; }
// Validates and stores date and time fields.
// FUNCTION: 0x0041D9F0
int __fastcall FUN_0041D9F0(char* p, void*, unsigned month, int day, short year, unsigned char hour, unsigned char minute, unsigned char second) {
 int result=SetMonth(p,month);
 if(!result) result=SetYear(p,year);
 if(!result) result=FUN_0041D510(p,(void*)day,day);
 if(!result) result=SetHour(p,hour);
 if(!result) result=SetMinute(p,minute);
 if(!result) result=SetSecond(p,second);
 return result;
}
