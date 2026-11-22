#include <time.h>
#include <string.h>
namespace DirtySDK {
extern const char *DAT_00BF1FE4[];
extern const char *DAT_00BF2004[];
unsigned int ds_timetosecs(const tm *);
// FUNCTION: 0x0044BCC0
unsigned int ds_strtotime(const char *p) {
 tm t;
 memset(&t, -1, sizeof(t));
 while (*p && *p <= ' ') ++p;
 int i;
 for (i=0; DAT_00BF1FE4[i]; ++i) {
  const char *s=DAT_00BF1FE4[i];
  if (p[0]==s[0] && p[1]==s[1] && p[2]==s[2]) {
   t.tm_wday=i;
   while (*p!=',' && *p!=' ' && *p) ++p;
   while (*p==',' || *p==' ') ++p;
   break;
  }
 }
 if (*p<'0' || *p>'9') {
  i=0;
  const char *s=DAT_00BF2004[0];
  if (DAT_00BF2004[0]) do {
   if (p[0]==s[0] && p[1]==s[1] && p[2]==s[2]) {
    t.tm_mon=i;
    while (*p && (*p<'0' || *p>'9')) ++p;
    int n=0;
    while (*p>='0' && *p<='9') { n=n*10+(*p&15); ++p; }
    if (n>0) t.tm_mday=n;
    break;
   }
  } while ((s=DAT_00BF2004[++i])!=0);
 }
 if (t.tm_mon<0 && *p>='0' && *p<='9' && (p[1]>'@' || p[2]>'@' || p[3]>'@')) {
  int n=0;
  while (*p>='0' && *p<='9') { n=n*10+(*p&15); ++p; }
  t.tm_mday=n;
  while (*p<'@') ++p;
  i=0;
  const char *s=DAT_00BF2004[0];
  if (DAT_00BF2004[0]) do {
   if (p[0]==s[0] && p[1]==s[1] && p[2]==s[2]) {
    t.tm_mon=i;
    while (*p && *p!=' ') ++p;
    break;
   }
  } while ((s=DAT_00BF2004[++i])!=0);
 }
 if (*p>='0' && *p<='9' && t.tm_mon<0) {
  int n=0;
  while (*p>='0' && *p<='9') { n=n*10+(*p&15); ++p; }
  t.tm_mon=n-1;
  if (*p) ++p;
  n=0;
  while (*p>='0' && *p<='9') { n=n*10+(*p&15); ++p; }
  t.tm_mday=n;
  if (*p) ++p;
 }
 while (*p && (*p<'0' || *p>'9')) ++p;
 if (*p>='0' && *p<='9' && p[1]!=':' && p[2]!=':') {
  int n=0;
  while (*p>='0' && *p<='9') { n=n*10+(*p&15); ++p; }
  if (n<=999) { if (n>=50) n+=1900; else n+=2000; }
  t.tm_year=n;
  while (*p && (*p<'0' || *p>'9')) ++p;
 }
 if (*p>='0' && *p<='9') {
  int n=*p++ & 15;
  if (*p>='0' && *p<='9') { n=n*10+(*p&15); ++p; }
  t.tm_hour=n;
  if (*p==':') ++p;
 }
 if (*p>='0' && *p<='9') {
  int n=*p++ & 15;
  if (*p>='0' && *p<='9') { n=n*10+(*p&15); ++p; }
  t.tm_min=n;
  if (*p==':') ++p;
 }
 if (*p>='0' && *p<='9') {
  int n=*p++ & 15;
  if (*p>='0' && *p<='9') { n=n*10+(*p&15); ++p; }
  t.tm_sec=n;
 }
 if (t.tm_year<0) {
  while (*p && (*p<'0' || *p>'9')) ++p;
  int n=0;
  while (*p>='0' && *p<='9') { n=n*10+(*p&15); ++p; }
  if (n>999) t.tm_year=n;
 }
 if (t.tm_year>1900) t.tm_year-=1900;
 return ds_timetosecs(&t);
}
}
