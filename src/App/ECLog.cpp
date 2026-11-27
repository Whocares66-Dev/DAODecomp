#include "ECLog.h"
#include "Multithreading/Mutex.h"
#include "ECFileAccess/FileAccess.h"
#include <string.h>
#include "ECBase/ECString.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <stdarg.h>
#include <stddef.h>
#include "IniFile.h"
#include "Stub.h"

struct EntryPrefix {
    ECBase::ECString channel;
    wchar_t suffix[270];
    __forceinline EntryPrefix(ECLog* log, int level) : channel(log->GetChannelName(level)) {}
};

extern "C" int __cdecl __vsnwprintf(wchar_t* buffer, size_t count, const wchar_t* format, va_list argptr);

extern "C" int __vsnwprintf(wchar_t* buffer, size_t count, const wchar_t* format, va_list argptr);

inline IniFile::~IniFile()
{
    Clear();
}

// From src/App/0x004BF180_ECLog_CloseLogFile.cpp
// FUNCTION: 0x004BF180
void ECLog::CloseLogFile()
{
    lock->Lock(-1);
    if (file != 0) {
        delete file;
        file = 0;
    }
    lock->Unlock();
}

// From src/App/0x004BF1C0_ECLog_SetChannelEnabled.cpp
// FUNCTION: 0x004BF1C0
void ECLog::SetChannelEnabled(unsigned short channel, bool enabled)
{
    lock->Lock(-1);
    if (channel <= 0x2f) {
        channelEnabled[(short)channel] = enabled;
    }
    else if (channel == 0x30) {
        memset(channelEnabled, enabled, 0x30);
    }
    channelEnabled[1] = 1;
    lock->Unlock();
}

// From src/Resources/0x004BF220_ECLog_DisableChannel.cpp
// FUNCTION: 0x004BF220
void ECLog::DisableChannel(unsigned short channel)
{
    lock->Lock(-1);
    SetChannelEnabled(channel, false);
    lock->Unlock();
}

// From src/App/0x004BF250_ECLog_ECLog.cpp
// FUNCTION: 0x004BF250
ECLog::~ECLog()
{
    if (file != 0) {
        file->Flush();
        delete file;
        file = 0;
    }
    if (lock != 0) {
        delete lock;
        lock = 0;
    }
}

// From src/App/0x004BF790_ECLog_WriteEntry.cpp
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

// From src/App/0x004BF960_ECLog_SetLogFile.cpp
// FUNCTION: 0x004BF960
void ECLog::SetLogFile(const ECBase::ECString* name, unsigned char mode, unsigned int codePage)
{
    ECBase::ECString* n = (ECBase::ECString*)name;
    if ((unsigned int)n->size() > 0 && mode > 0) {
        this->mode = mode;
        this->unk44 = 0;
        if (codePage > 0) {
            this->entryLimit = codePage;
        }
        logName.operator=(*n);
        OpenLogFile();
    }
}

// From src/App/0x004BF9A0_ECLog_Log.cpp
// FUNCTION: 0x004BF9A0
void ECLog::Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...)
{
    if (level <= 0x30 && log->channelEnabled[(short)level] != 0) {
        log->lock->Lock(-1);
        wchar_t* buf = log->lineBuffer;
        buf[0] = L'\0';
        if (fmt != 0) {
            va_list args;
            va_start(args, fmt);
            __vsnwprintf(buf, 0x400, fmt, args);
        }
        log->WriteEntry(file, line, level, buf, true);
        log->lock->Unlock();
    }
}

// From src/App/0x004BFA20_ECLog_LogNoFlush.cpp
// FUNCTION: 0x004BFA20
void ECLog::LogNoFlush(void* log, const wchar_t* file, int line, int level, const wchar_t* fmt, ...)
{
    ECLog* self = (ECLog*)log;
    unsigned short ch = (unsigned short)level;
    if (ch <= 0x30 && self->channelEnabled[(short)ch] != 0) {
        self->lock->Lock(-1);
        wchar_t* buf = self->lineBuffer;
        *buf = L'\0';
        if (fmt != 0) {
            va_list args;
            va_start(args, fmt);
            __vsnwprintf(buf, 0x400, fmt, args);
        }
        self->WriteEntry(file, line, level, buf, false);
        self->lock->Unlock();
    }
}

// FUNCTION: 0x004BFAA0
void ECLog::LoadIni()
{
    if (Stub::ReturnFalse()) {
        return;
    }

    ECBase::ECString value;
    IniFile ini;
    for (unsigned int i = 0; i < 0x30; ++i) {
        if (ini.ReadIniString(value, L".\\ECLog.ini", L"LogTypes", s_channelNames[i])) {
            channelEnabled[i] = value.WideToLongSigned() > 0;
        }
    }
    if (ini.ReadIniString(value, L".\\ECLog.ini", L"Format", L"AppendFileNLine")) {
        unk884 = value.WideToLongSigned() > 0;
    }
}
