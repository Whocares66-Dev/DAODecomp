namespace DirtySDK {
struct tm { int sec, min, hour, mday, mon, year, wday, yday, isdst; };
void ds_secstotime(tm*, unsigned int);
// FUNCTION: 0x0044BC30
unsigned int ds_timetosecs(const tm* t) {
 unsigned int low = 0, high = 0xffffffff, mid;
 int diff;
 tm result;
 do {
  mid = (high & low & 1) + (high >> 1) + (low >> 1);
  ds_secstotime(&result, mid);
  if ((diff = result.year - t->year) == 0 &&
      (diff = result.mon - t->mon) == 0 &&
      (diff = result.mday - t->mday) == 0 &&
      (diff = result.hour - t->hour) == 0 &&
      (diff = result.min - t->min) == 0 &&
      (diff = result.sec - t->sec) == 0) break;
  if (low == high) break;
  if (diff > 0) high = mid - 1; else low = mid + 1;
 } while (low <= high);
 return diff == 0 ? mid : 0;
}
}
