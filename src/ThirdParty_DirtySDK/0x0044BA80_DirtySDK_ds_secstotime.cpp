#include <time.h>
namespace DirtySDK {
extern int DAT_00ae6858[2][12];
// FUNCTION: 0x0044BA80
tm* ds_secstotime(tm* out, unsigned secs) {
 int days = secs / 86400;
 int rem = secs % 86400;
 out->tm_sec = rem % 60;
 rem /= 60;
 out->tm_min = rem % 60;
 out->tm_hour = rem / 60;
 int year = 1970;
 int yearDays;
 for (;;) {
  yearDays = ((year & 3) == 0 && (year % 100 || !(year % 400))) ? 366 : 365;
  if (days < yearDays) break;
  int next = year + days / 366;
  if (next == year) ++next;
  days += (year-next)*365 + (year-1)/400 - (next-1)/400 - (year-1)/100 + (next-1)/100 + (year-1)/4 - (next-1)/4;
  year = next;
 }
 out->tm_year = year - 1900;
 int* month = DAT_00ae6858[yearDays & 1];
 out->tm_yday = days;
 out->tm_mon = 0;
 int monthDays = *month;
 while (days >= monthDays) { ++out->tm_mon; ++month; days -= monthDays; monthDays = *month; }
 out->tm_mday = days + 1;
 out->tm_isdst = 0;
 return out;
}
}
