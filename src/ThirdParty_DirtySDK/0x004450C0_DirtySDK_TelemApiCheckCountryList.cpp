#include <string.h>

namespace DirtySDK {
struct TelemApiRef {
    char pad0[0x98];
    char locale[4];
    char countryList[0x400];
    int countryListed;
};

void TagFieldGetString(const char* src, char* dst, int size, const char* fallback);
int ds_strnicmp(const char* a, const char* b, unsigned int count);

// FUNCTION: 0x004450C0
void TelemApiCheckCountryList(TelemApiRef* api) {
    char country[3];
    const char* locale = api->locale;
    const char* entry = api->countryList;
    const unsigned length = strlen(locale);
    if (length) {
        for (; entry && *entry; entry += 3) {
            TagFieldGetString(entry, country, sizeof(country), "");
            if (ds_strnicmp(locale, country, 2) == 0) {
                api->countryListed = 1;
                return;
            }
        }
        api->countryListed = 0;
    } else {
        api->countryListed = length;
    }
}
}
