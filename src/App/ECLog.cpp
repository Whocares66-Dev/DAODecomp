// The original translation unit of the object 0x004BF0B0..0x004BFF10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AppPCH.h"
#include "ECLog.h"
#include "Multithreading/Mutex.h"
#include "ECFileAccess/FileAccess.h"
#include <windows.h>
#include <shlobj.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <stdarg.h>
#include <stddef.h>
#include <time.h>
#include "IniFile.h"
#include "Core/ListQueue.h"
#include "ECBase/ECDynArray.h"
#include <xlocale>
#include "ECBase/ECString.h"
#include "Gff4/FlatFile.h"
#include <sstream>
#include <vector>

bool IsLogSuppressed();

extern ECBase::ECString g_emptyString;

extern const unsigned int DAT_00AF0440;

extern const unsigned int DAT_00AF045C;

extern const unsigned char DAT_00AF0462;

extern "C" unsigned long __stdcall GetTickCount(); // called through the import thunk, not dllimport

inline IniFile::~IniFile()
{
    Clear();
}

// The CRT's inline swprintf (<swprintf.inl>), first used in link order by this unit.
// FUNCTION: 0x004BF090 swprintf

// FUNCTION: 0x004BF0B0
ECBase::ECString ECLog::GetChannelName(unsigned int id)
{
    if (id < 0x30)
    {
        return ECBase::ECString(s_channelNames[id]);
    }
    ECBase::ECString name;
    ECBase::ECString::Format(&name, L"%d", id);
    return ECBase::ECString(name);
}

// From src/App/0x004BF180_ECLog_CloseLogFile.cpp
// FUNCTION: 0x004BF180
void ECLog::CloseLogFile()
{
    lock->Lock(-1);
    if (file != 0)
    {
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
    if (channel <= 0x2f)
    {
        channelEnabled[(short)channel] = enabled;
    }
    else if (channel == 0x30)
    {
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
    if (file != 0)
    {
        file->Flush();
        delete file;
        file = 0;
    }
    if (lock != 0)
    {
        delete lock;
        lock = 0;
    }
}

// FUNCTION: 0x004BF300
void ECLog::SetIniPath(const ECBase::ECString &path)
{
    unsigned int count = path.length();
    if (count > 0x104)
    {
        count = 0x104;
    }
    wcsncpy(s_iniPath, path.c_str(), count);
}

// From src/Core/0x004BF350_ECBase_ECString_operator_wchar_t_const.cpp
// FUNCTION: 0x004BF350
ECBase::ECString ECBase::ECString::operator+(wchar_t ch) const
{
    ECString result(*this);
    result.append(1, ch);
    return result;
}

// FUNCTION: 0x004BF3D0
void ECLog::OpenLogFile()
{
    if (!enabled)
    {
        return;
    }
    lock->Lock(-1);
    if (file != 0)
    {
        delete file;
        file = 0;
    }
    logFileIndex = 1;
    ECBase::ECString name = logFolder + logName + L'_' + (long)logFileIndex + L".log";
    file = new ECFileAccess::FileAccess(name, DAT_00AF0440, DAT_00AF045C, 2);
    if (file != 0 && file->handle != (void *)-1)
    {
        file->Seek(DAT_00AF0462, 0, 0);
    }
    wcsncpy(s_logFilePath, name.c_str(), name.length() > 0x104 ? 0x104 : name.length());
    if (file != 0 && file->handle != (void *)-1)
    {
        {
            ECBase::ECString ts = g_emptyString;
            if (!writeWide)
            {
                file->WriteUtf16Bom();
            }
            __int64 t;
            _time64(&t);
            wchar_t *ct = _wctime64(&t);
            ts.Assign(ct);
            ts = ts.CheckedSubstring(0, ts.length() - 1);
            ts.append(L"\r\n========================================================="
                      L"=======================");
            ts.append(L"\r\nLEVEL\tMESSAGE");
            ts.append(L"\r\n");
            if (!writeWide)
            {
                file->WriteWString(ts, ts.length());
            }
            else
            {
                size_t converted = 0;
                const wchar_t *p = ts.c_str();
                size_t size = (wcslen(p) + 1) * 2;
                char *dst = (char *)malloc(size);
                wcstombs_s(&converted, dst, size, ts.c_str(), size);
                file->Write(dst, 1, strlen(dst));
                free(dst);
            }
        }
    }
    else
    {
        if (file != 0)
        {
            delete file;
            file = 0;
        }
    }
    entryCount = 0;
    lock->Unlock();
}

// From src/App/0x004BF790_ECLog_WriteEntry.cpp
// FUNCTION: 0x004BF790
void ECLog::WriteEntry(const wchar_t *srcFile, int line, short level, wchar_t *msg, bool flush)
{
    if (enabled && file != 0)
    {
        if (entryCount > entryLimit)
        {
            OpenLogFile();
        }
        ECBase::ECString channel = GetChannelName(level);
        wchar_t suffix[270];
        suffix[0] = 0;
        wchar_t buf[1024];
        _snwprintf(buf, 0x3ff, L"%ls\t%ls%ls\r\n", channel.c_str(), msg, suffix);
        if (!writeWide)
        {
            unsigned int len = wcslen(buf);
            file->WriteWString(buf, len);
        }
        else
        {
            size_t converted = 0;
            size_t size = wcslen(buf) * 2 + 2;
            char *dst = (char *)malloc(size);
            wcstombs_s(&converted, dst, size, buf, size);
            file->Write(dst, 1, strlen(dst));
            free(dst);
        }
        if (flush)
        {
            file->Flush();
        }
    }
}

// From src/App/0x004BF960_ECLog_SetLogFile.cpp
// FUNCTION: 0x004BF960
void ECLog::SetLogFile(const ECBase::ECString *name, unsigned char mode, unsigned int codePage)
{
    if (name->size() > 0 && mode > 0)
    {
        this->mode = mode;
        this->logFileIndex = 0;
        if (codePage > 0)
        {
            this->entryLimit = codePage;
        }
        logName = *name;
        OpenLogFile();
    }
}

// From src/App/0x004BF9A0_ECLog_Log.cpp
// FUNCTION: 0x004BF9A0
void ECLog::Log(ECLog *log, const wchar_t *file, int line, unsigned short level, const wchar_t *fmt, ...)
{
    if (level <= 0x30 && log->channelEnabled[(short)level] != 0)
    {
        log->lock->Lock(-1);
        wchar_t *buf = log->lineBuffer;
        buf[0] = L'\0';
        if (fmt != 0)
        {
            va_list args;
            va_start(args, fmt);
            _vsnwprintf(buf, 0x400, fmt, args);
        }
        log->WriteEntry(file, line, level, buf, true);
        log->lock->Unlock();
    }
}

// From src/App/0x004BFA20_ECLog_LogNoFlush.cpp
// FUNCTION: 0x004BFA20
void ECLog::LogNoFlush(void *log, const wchar_t *file, int line, int level, const wchar_t *fmt, ...)
{
    ECLog *self = (ECLog *)log;
    unsigned short ch = (unsigned short)level;
    if (ch <= 0x30 && self->channelEnabled[(short)ch] != 0)
    {
        self->lock->Lock(-1);
        wchar_t *buf = self->lineBuffer;
        *buf = L'\0';
        if (fmt != 0)
        {
            va_list args;
            va_start(args, fmt);
            _vsnwprintf(buf, 0x400, fmt, args);
        }
        self->WriteEntry(file, line, level, buf, false);
        self->lock->Unlock();
    }
}

// FUNCTION: 0x004BFAA0
void ECLog::LoadIni()
{
    if (IsLogSuppressed())
    {
        return;
    }

    ECBase::ECString value;
    IniFile ini;
    for (unsigned int i = 0; i < 0x30; ++i)
    {
        if (ini.ReadIniString(value, L".\\ECLog.ini", L"LogTypes", s_channelNames[i]))
        {
            channelEnabled[i] = value.WideToLongSigned() > 0;
        }
    }
    if (ini.ReadIniString(value, L".\\ECLog.ini", L"Format", L"AppendFileNLine"))
    {
        appendFileAndLine = value.WideToLongSigned() > 0;
    }
}

// FUNCTION: 0x004BFD00
ECLog::ECLog()
{
    tick = GetTickCount();
    entryLimit = 0xfde8;
    entryCount = 0;
    logFileIndex = 0;
    unk46 = 0;
    file = 0;
    appendFileAndLine = 1;
    mode = 4;
    unk88C = 0;
    enabled = true;
    suppressWarningPopups = 0;
    unk879 = 0;
    unk87B = 0;
    writeWide = false;
    memset(channelEnabled, 1, 0x30);
    if (!IsLogSuppressed())
    {
        channelEnabled[0x20] = 0;
        channelEnabled[0x1d] = 0;
        channelEnabled[0x1e] = 0;
        channelEnabled[0x19] = 0;
        channelEnabled[0x21] = 0;
        channelEnabled[0x14] = 0;
        channelEnabled[0x17] = 0;
        channelEnabled[0x11] = 0;
        channelEnabled[0xd] = 0;
        channelEnabled[0x27] = 0;
        channelEnabled[0x2a] = 0;
        channelEnabled[0x2c] = 0;
        channelEnabled[0x2f] = 0;
    }
    channelEnabled[0x2b] = 1;
    wchar_t path[260];
    wchar_t buf[260];
    HRESULT hr = SHGetFolderPathW(0, 5, 0, 0, path);
    if (hr == 0)
    {
        swprintf(buf, L"%ls\\BioWare\\Dragon Age\\Logs\\", path);
    }
    else
    {
        swprintf(buf, L"..\\Logs\\");
    }
    SetLogFolder(buf);
    logName.Assign(L"DragonAge");
    LoadIni();
    lock = new Multithreading::Mutex(true, 0);
}

__declspec(noinline) ECBase::ECString &ECLog::SetLogFolder(const ECBase::ECString &folder)
{
    return logFolder = folder;
}

const wchar_t *ECLog::s_channelNames[0x30] = {L"Error",
                                              L"Assert",
                                              L"Warning",
                                              L"Logging",
                                              L"File Access",
                                              L"ResMan",
                                              L"World Database",
                                              L"Input",
                                              L"Compression",
                                              L"Memory",
                                              L"Memory Heap",
                                              L"Finite State",
                                              L"AI Manager",
                                              L"GUI",
                                              L"DA Download Manager (DADM)",
                                              L"Network",
                                              L"Physics",
                                              L"Pathfinding",
                                              L"Compiler",
                                              L"SniffTest",
                                              L"Script",
                                              L"Audio",
                                              L"General",
                                              L"GFF",
                                              L"Netlayer",
                                              L"Animation",
                                              L"Graphics",
                                              L"Toolset Main Application",
                                              L"Toolset Plugin System",
                                              L"Combat",
                                              L"CombatDebug",
                                              L"Platform",
                                              L"Gameside Animation",
                                              L"Game Object Update",
                                              L"Dialog",
                                              L"Smart Objects",
                                              L"Facial Animation",
                                              L"Environments",
                                              L"Profiling",
                                              L"Stats",
                                              L"ScriptClient",
                                              L"AreaTransition",
                                              L"LayoutStreaming",
                                              L"DialogLog",
                                              L"2DASystem",
                                              L"INISystem",
                                              L"OnlineFeatures",
                                              L"Plasma"};

wchar_t ECLog::s_iniPath[260] = {0};

wchar_t ECLog::s_logFilePath[260] = {0};

// Startup-constructed log arrays and pending queue immediately following s_logFilePath
// (0x00C2BDC8, 0x00C2BDD8, 0x00C2BDE8; inits 0x00ACEBD0, 0x00ACEBF0, 0x00ACEC10).
// FUNCTION: 0x00ACEBD0 `dynamic initializer for 's_logChannels''
// FUNCTION: 0x00AD5780 `dynamic atexit destructor for 's_logChannels''
static ECBase::ECDynArray<void *> s_logChannels(0);

// FUNCTION: 0x00ACEBF0 `dynamic initializer for 's_logFilters''
// FUNCTION: 0x00AD5790 `dynamic atexit destructor for 's_logFilters''
static ECBase::ECDynArray<void *> s_logFilters(0);

// FUNCTION: 0x00ACEC10 `dynamic initializer for 's_logPendingQueue''
// FUNCTION: 0x00AD57A0 `dynamic atexit destructor for 's_logPendingQueue''
static Core::ListQueue<unsigned int> s_logPendingQueue(0);
