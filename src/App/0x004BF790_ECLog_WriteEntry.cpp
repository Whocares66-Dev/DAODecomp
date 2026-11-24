#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <string.h>
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"

class ECLog {
public:
    void OpenLogFile();
    ECBase::ECString GetChannelName(int channel);
    void WriteEntry(const wchar_t* srcFile, int line, short level, wchar_t* msg, bool flush);
    char pad0[0x38];
    ECFileAccess::FileAccess* file;
    unsigned int entryCount;
    unsigned int entryLimit;
    char pad1[0x878 - 0x44];
    bool enabled;
    char pad2[0x87c - 0x879];
    bool writeWide;
};

struct EntryPrefix {
    ECBase::ECString channel;
    wchar_t suffix[270];
    __forceinline EntryPrefix(ECLog* log, int level) : channel(log->GetChannelName(level)) {}
};

// FUNCTION: 0x004BF790
void ECLog::WriteEntry(const wchar_t* srcFile, int line, short level, wchar_t* msg, bool flush)
{
    if (enabled && file != 0) {
        if (entryCount > entryLimit) {
            OpenLogFile();
        }
        EntryPrefix prefix(this, level);
        prefix.suffix[0] = 0;
        wchar_t buf[1024];
        _snwprintf(buf, 0x3ff, L"%ls\t%ls%ls\r\n", prefix.channel.c_str(), msg, prefix.suffix);
        if (!writeWide) {
            unsigned int len = wcslen(buf);
            ECBase::ECString temp(buf);
            file->WriteWString(temp, len);
        } else {
            size_t converted = 0;
            size_t size = wcslen(buf) * 2 + 2;
            char* dst = (char*)malloc(size);
            wcstombs_s(&converted, dst, size, buf, size);
            file->Write(dst, 1, strlen(dst));
            free(dst);
        }
        if (flush) {
            file->Flush();
        }
    }
}
