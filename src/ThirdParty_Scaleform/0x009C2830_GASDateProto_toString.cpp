#include <stddef.h>
#include "GASObjectInterface.h"
struct RefObj { char* text; int a,b; volatile int refs; void FUN_009802B0(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); };
struct GASStringContext { char pad[0x23c]; FUN_009804B0Receiver receiver; };
struct Env { char pad[0x78]; GASStringContext* context; };
struct DateArg { int pad; GASValue* result; int* date; char padC[12]; Env* env; bool FUN_00982E20(int); void FUN_00982E40(const char*,int,int); };
class GASDateProto { public: static void toString(DateArg*); };
extern char DAT_00B51770[];
extern int DAT_00B53618[2][12];
extern const char* DAT_00C1B190[];
extern const char* DAT_00C1B1AC[];
unsigned char __fastcall FUN_009C0C00(int);

int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
// FUNCTION: 0x009C2830
void GASDateProto::toString(DateArg* arg) {
 char buffer[128];
 if (!arg->FUN_00982E20(0x22)) { arg->FUN_00982E40(DAT_00B51770,0,0); return; }
 int* p = arg->date ? arg->date - 4 : 0;
 int year=p[21]; int month=0, foundMonth=0, date=0;
 int rem=year%4;
 for (;month<12;++month) {
  int day=p[22]; int leap=rem==0 && (year%100!=0 || year%400==0);
  if(day<DAT_00B53618[(unsigned char)leap][month]) {
   foundMonth=month; int previous=month ? DAT_00B53618[FUN_009C0C00(year)][month-1] : 0;
   date=day-previous+1; break;
  }
 }
 
 FUN_0090B0D0(buffer,128,"%s %s %2d %02d:%02d:%02d GMT%+03d%02d %d",DAT_00C1B190[(*(long long*)(p+18)/86400000LL+4)%7],DAT_00C1B1AC[foundMonth],date,p[20]/3600000,(p[20]%3600000)/60000,(p[20]%60000)/1000,p[23]/3600000,(p[23]%3600000)/60000,year);
 GASStringContext* context=arg->env->context; RefObj* obj=context->receiver.FUN_009804B0(buffer);
 ++obj->refs; GASValue* result=arg->result;
 if(result->type>=5) result->FUN_00983360();
 result->type=5; result->data0=(int)obj; ++obj->refs;
 if(--obj->refs==0) obj->FUN_009802B0();
}


