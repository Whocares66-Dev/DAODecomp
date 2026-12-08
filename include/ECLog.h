#pragma once
#include "ECBase/ECString.h"
#include <stddef.h>
namespace ECFileAccess
{
class FileAccess;
}
namespace Multithreading
{
class Mutex;
}

class ECLog
{
  public:
    void CloseLogFile();                         // 0x004BF180
    void DisableChannel(unsigned short channel); // 0x004BF220
    ECLog();                                     // 0x004BFD00
    void LoadIni();                              // 0x004BFAA0
    static const wchar_t *s_channelNames[0x30];  // 0x00BF4698
    static wchar_t s_iniPath[260];               // 0x00C2B9B8
    static wchar_t s_logFilePath[260];           // 0x00C2BBC0
    static void Log(ECLog *log, const wchar_t *file, int line, unsigned short level, const wchar_t *fmt,
                    ...);                                                                                 // 0x004BF9A0
    static void LogNoFlush(ECLog *log, const wchar_t *file, int line, int level, const wchar_t *fmt, ...); // 0x004BFA20
    ECBase::ECString GetChannelName(unsigned int id);                                                     // 0x004BF0B0
    void OpenLogFile();                                                                                   // 0x004BF3D0
    ECBase::ECString &SetLogFolder(const ECBase::ECString &folder); // 0x0057F630, folded assignment at +0x1C
    void SetChannelEnabled(unsigned short channel, bool enabled);   // 0x004BF1C0
    void SetIniPath(const ECBase::ECString &path);                  // 0x004BF300
    void SetLogFile(const ECBase::ECString *name, unsigned char mode,
                    unsigned int codePage); // 0x004BF960
    void WriteEntry(const wchar_t *srcFile, int line, short level, wchar_t *msg,
                    bool flush); // 0x004BF790
    ~ECLog();                    // 0x004BF250

    ECBase::ECString logName;            // +0x0
    ECBase::ECString logFolder;          // +0x1C
    ECFileAccess::FileAccess *file;      // +0x38
    unsigned int entryCount;             // +0x3C
    unsigned int entryLimit;             // +0x40
    unsigned char logFileIndex;          // +0x44
    unsigned char mode;                  // +0x45
    unsigned char unk46;                 // +0x46
    unsigned char unk47;                 // +0x47
    wchar_t lineBuffer[1024];            // +0x48
    unsigned char channelEnabled[48];    // +0x848
    bool enabled;                        // +0x878
    unsigned char unk879;                // +0x879
    unsigned char suppressWarningPopups; // +0x87A
    unsigned char unk87B;                // +0x87B
    bool writeWide;                      // +0x87C
    char pad_087D[0x3];                  // +0x87D nothing proves a field here
    Multithreading::Mutex *lock;         // +0x880
    unsigned char appendFileAndLine;     // +0x884
    char pad_0885[0x3];                  // +0x885 nothing proves a field here
    unsigned int tick;                   // +0x888
    unsigned int unk88C;                 // +0x88C
};
