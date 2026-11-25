#pragma once
// Drafted by tools/gen_headers.py for ConversationFile: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class ConversationFile {
public:
    int EndPlotFlag();  // 0x007EF190
    const wchar_t* EndPlotGuid();  // 0x007EEF90
    bool EndPlotTest();  // 0x007EF210
    const wchar_t* EndScript();  // 0x007EF010
    int EndScriptParameter();  // 0x007EF290
    unsigned int LineChildCount(unsigned int line);  // 0x007EF5B0
    const unsigned int* LineChildren(unsigned int line);  // 0x007EF610
    int LineCondPlotFlag(unsigned int line);  // 0x007EF740
    const wchar_t* LineCondPlotGuid(unsigned int line);  // 0x007EF6B0
    unsigned char LineCondPlotTest(unsigned int line);  // 0x007EF7D0

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
typedef char ConversationFile_size[sizeof(ConversationFile) == 0x1 ? 1 : -1];
