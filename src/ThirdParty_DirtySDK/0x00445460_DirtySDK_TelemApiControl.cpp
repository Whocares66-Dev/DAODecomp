#include <string.h>
namespace DirtySDK {
struct TelemApiRef { char pad0[0x9c]; char country[0x400]; char pad49c[4]; int unbl; char pad4a4[0x24]; char logc; char auth; char pad4ca[0x1a2]; unsigned size; char pad670[8]; unsigned flags; unsigned threshold; int time; };
void TelemApiCheckCountryList(TelemApiRef*);
// FUNCTION: 0x00445460
int TelemApiControl(TelemApiRef* api, int selector, int value, const char* text) {
 int result = 0;
 if (!api) return 0;
 switch(selector) {
 case 'auth': api->auth = (char)value; break;
 case 'cdbl': if (text) { strncpy(api->country,text,0x400); TelemApiCheckCountryList(api); } break;
 case 'halt': if (!value) api->flags &= ~4; else api->flags |= 4; break;
 case 'logc':
  if (!value) api->logc = 0;
  else if ((char)value == '+' || (char)value == '-' || (char)value == '~' || (char)value == '=' || ((char)value >= '0' && (char)value <= '9') || ((char)value >= 'A' && (char)value <= 'Z') || ((char)value >= 'a' && (char)value <= 'z')) api->logc = (char)value;
  else result = -1;
  break;
 case 'thrs': if ((unsigned)value <= 100) api->threshold = api->size * (unsigned)value / 100; if (!api->threshold) api->threshold = 1; break;
 case 'time': if (value >= 0) api->time = value; break;
 case 'unbl': api->unbl = value <= 0; break;
 }
 return result;
}
}

