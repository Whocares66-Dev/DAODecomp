#pragma once
#include "NoWinClassMacros.h"
#include "Messages/MessageObserver.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Resources.h"
#include "Gff4/ImageView.h"
#include "RimLoadedMessage.h"
#include "RimUnloadedMessage.h"
// <windows.h> (via Resources.h) maps these engine member names to its A/W
// functions.
#undef GetClassInfo
#undef RegisterClass

class CClientExoApp;
class TlkFile
{
  public:
    Gff4::ImageView image;
    ECBase::ECString fileName;
    TlkFile(ECBase::ECString);
    const wchar_t *FindString(unsigned);
    TlkFile *Create(ECBase::ECString);
}; // Create: the exe passes ecx (the caller's this) and ignores it

class CTlkTable : public Messages::MessageObserver
{
  public:
    struct TlkEntry
    {
        TlkFile *file;
        Resources res;
        bool female;
    };
    static Messages::ClassInfo s_classInfo;
    static Messages::ClassInfo *StaticClassInfo();
    CTlkTable();
    CTlkTable(const CTlkTable &);
    virtual Messages::ClassInfo *GetClassInfo();
    virtual Messages::MessageObserver *Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CTlkTable();
    bool GetString(unsigned, ECBase::ECString *, int);
    bool UnloadFile(const ECBase::ECString &);
    bool HandleMessage(const RimLoadedMessage &);
    bool HandleMessage(const RimUnloadedMessage &);
    bool LoadFile(const ECBase::ECString &, const ECBase::ECString &, bool);
    bool LoadTables(const ECBase::ECString &);
    static void __fastcall CreateGlobal(CClientExoApp *); // 0x005D64E0
    void SetGender(bool);
    char tlkFlag; // +0x1C: set by callers, never read in GetString lookup
    int reserved20;
    // +0x24: RemoveAt 0x004E4B10, InsertAt 0x004E56E0, s_default 0x00C2C0D0
    // (ECDynArray<TlkEntry>)
    ECBase::ECDynArray<TlkEntry> entries;
};
