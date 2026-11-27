#pragma once
// GUI::CharGenMorphConfig: the character generator's morph configuration (an expat-read XML file).
// Methods: the matched ones (src/GUI/*CharGenMorphConfig*) and LookupKeyword (0x007FFD70).
// Data: +0x0..+0x240 hold 46 vectors (the constructor 0x00802CD0 and destructor 0x007FFC10 build and free them);
// their element types are not settled yet (std::wstring or ECBase::ECString), so the bytes stay padding here.
// sizeof is unproven beyond +0x240.

#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include <stddef.h>

namespace GUI {
class CharGenMorphConfig {
public:
    // One row of a keyword table LookupKeyword searches: a keyword (null ends nothing; a null keyword never matches)
    // and the value returned for it. 8 bytes a row (0x007FFD70 indexes rows by *8 and reads the value at +4).
    struct KeywordEntry {
        const wchar_t* keyword;
        int value;
    };

    CharGenMorphConfig();                                                            // 0x00802CD0
    ~CharGenMorphConfig();                                                           // 0x007FFC10
    static CharGenMorphConfig* __cdecl Get();                                        // 0x008042D0
    bool Load(void* resourceName);                                                   // 0x00802290
    void HandleElement(const wchar_t* name, const KeywordEntry* atts, int count);    // 0x00800B20
    void HandleEndElement(void* name);                                               // 0x007FF990
    static void __cdecl StartElementCallback(void* userData, const char* name, const char** atts);  // 0x00802260
    static void __cdecl EndElementCallback(void* userData, void* name);              // 0x007FFA60
    static int __cdecl LookupKeyword(const KeywordEntry* entries, int count, const wchar_t* key);  // 0x007FFD70

    ECBase::ECDynArray<unsigned int> ptrs0;                  // +0x00
    ECBase::ECDynArray<ECBase::ECString> headPresets[6];     // +0x10
    ECBase::ECDynArray<ECBase::ECString> list70[6];          // +0x70
    ECBase::ECDynArray<unsigned int> listD0[6];              // +0xD0
    ECBase::ECDynArray<ECBase::ECString> beards[6];          // +0x130
    ECBase::ECDynArray<ECBase::ECString> hairColors;         // +0x190
    ECBase::ECDynArray<ECBase::ECString> skinTones;          // +0x1A0
    ECBase::ECDynArray<ECBase::ECString> eyeColors;          // +0x1B0
    ECBase::ECDynArray<ECBase::ECString> eyeShadowColors;    // +0x1C0
    ECBase::ECDynArray<ECBase::ECString> blushColors;        // +0x1D0
    ECBase::ECDynArray<ECBase::ECString> lipColors;          // +0x1E0
    ECBase::ECDynArray<ECBase::ECString> eyebrowColors;      // +0x1F0
    ECBase::ECDynArray<ECBase::ECString> beardColors;        // +0x200
    ECBase::ECDynArray<ECBase::ECString> tattooColors;       // +0x210
    ECBase::ECDynArray<ECBase::ECString> tattoos;            // +0x220
    ECBase::ECDynArray<ECBase::ECString> skinComplexions;    // +0x230
};
}
typedef char GUI__CharGenMorphConfig_off_beards[offsetof(GUI::CharGenMorphConfig, beards) == 0x130 ? 1 : -1];
typedef char GUI__CharGenMorphConfig_off_hairColors[offsetof(GUI::CharGenMorphConfig, hairColors) == 0x190 ? 1 : -1];
typedef char GUI__CharGenMorphConfig_off_tattoos[offsetof(GUI::CharGenMorphConfig, tattoos) == 0x220 ? 1 : -1];
typedef char GUI__CharGenMorphConfig_size[sizeof(GUI::CharGenMorphConfig) == 0x240 ? 1 : -1];
