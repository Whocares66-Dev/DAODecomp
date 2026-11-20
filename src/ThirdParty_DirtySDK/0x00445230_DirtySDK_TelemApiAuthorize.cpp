#include <string.h>
namespace DirtySDK {
struct TelemApiRef { char pad0[8]; char text[128]; unsigned int address; int number; char pad90[8]; char locale[4]; char pad9c[0x414]; unsigned int tick; };
unsigned int TagFieldGetAddress(unsigned char*, unsigned int);
int TagFieldGetNumber(const char*, int);
void TagFieldGetString(const char*, char*, int, const char*);
void TelemApiCheckCountryList(TelemApiRef*);
unsigned int NetTick();
// FUNCTION: 0x00445230
int TelemApiAuthorize(TelemApiRef* ref, char* grant) {
    ref->address = TagFieldGetAddress((unsigned char*)grant, 0);
    char* p = strchr(grant, ',');
    if (!p) return 0x6d697373;
    char* next = p + 1;
    ref->number = TagFieldGetNumber(next, 0);
    p = strchr(next, ',');
    if (!p) return 0x6d697373;
    TagFieldGetString(p + 3, ref->locale, 4, "");
    char* end = strchr(ref->locale, ',');
    if (end) *end = 0;
    TelemApiCheckCountryList(ref);
    p = strchr(p + 1, ',');
    if (!p) return 0x6d697373;
    TagFieldGetString(p + 1, ref->text, 128, "");
    ref->tick = NetTick();
    return 0;
}
}

