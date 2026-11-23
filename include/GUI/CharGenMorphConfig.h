#pragma once
// GUI::CharGenMorphConfig: the character generator's morph configuration (an expat-read XML file).
// Methods: the matched ones (src/GUI/*CharGenMorphConfig*) and LookupKeyword (0x007FFD70).
// Data: +0x0..+0x240 hold 46 vectors (the constructor 0x00802CD0 and destructor 0x007FFC10 build and free them);
// their element types are not settled yet (std::wstring or ECBase::ECString), so the bytes stay padding here.
// sizeof is unproven beyond +0x240.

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
    static void* __cdecl Get();                                                      // 0x008042D0
    bool Load(void* resourceName);                                                   // 0x00802290
    void HandleEndElement(void* name);                                               // 0x007FF990
    static void __cdecl StartElementCallback(void* userData, const char* name, const char** atts);  // 0x00802260
    static void __cdecl EndElementCallback(void* userData, void* name);              // 0x007FFA60
    static int __cdecl LookupKeyword(const KeywordEntry* entries, int count, const wchar_t* key);  // 0x007FFD70

    char pad0[0x240];
};
}
