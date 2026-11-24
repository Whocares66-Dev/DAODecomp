#include "../../include/CTlkTable.h"
#include "MessageRegistry.h"
 
namespace ECResMan { class ResMan { public: bool HasResource(const ECBase::ECString&); }; ResMan* __cdecl Manager(); }
struct ClientOptions { int pad[0x118/4]; Stub langOption; }; extern ClientOptions* g_ClientOptions;
ECBase::ECString __cdecl FUN_004C35F0(const wchar_t*,void*); extern unsigned DAT_00AF046C;
typedef Messages::Private::MemberFunctionMessageHandler<CTlkTable,RimLoadedMessage,&CTlkTable::HandleMessage> RimLoadedHandler;
class UnkC8Object { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void* vf10(); };
class EclipseGame { public: char pad0[0xc8]; UnkC8Object* unkC8; static EclipseGame* Get(); }; extern CTlkTable* g_tlkTable;
// From src/Resources/0x004E4990_CTlkTable_GetString.cpp
// FUNCTION: 0x004E4990
bool CTlkTable::GetString(unsigned int strref, ECBase::ECString* out, int unused)
{
    for (unsigned int i = 0; i < entries.size(); ++i) {
        const TlkEntry& e = static_cast<const ECBase::ECDynArray<TlkEntry>&>(entries)[i];
        const wchar_t* pw = (const wchar_t*)e.file->FindString(strref);
        if (pw) { out->Assign(pw); return true; }
    }
    return false;
}

// From src/Resources/0x004E4B10 (ECDynArray<CTlkTable::TlkEntry>::RemoveAt)
// FUNCTION: 0x004E4B10
template<> void ECBase::ECDynArray<CTlkTable::TlkEntry>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size())
        this->erase(this->begin() + index, this->begin() + index + 1);
}

// From src/Resources/0x004E4BD0_CTlkTable_UnloadFile.cpp
// FUNCTION: 0x004E4BD0
bool CTlkTable::UnloadFile(const ECBase::ECString& name)
{
    for (unsigned index = 0; index < entries.size(); ++index) {
        TlkFile* file = static_cast<const ECBase::ECDynArray<TlkEntry>&>(entries)[index].file;
        if (file && file->fileName == name) {
            delete file;
            entries.RemoveAt(index);
            --index;
        }
    }
    return true;
}

// From src/Resources/0x004E4CA0_CTlkTable_CTlkTable.cpp
// FUNCTION: 0x004E4CA0
CTlkTable::~CTlkTable()
{
    for (unsigned i = 0; i < entries.size(); ++i) {
        TlkFile* p = static_cast<const ECBase::ECDynArray<TlkEntry>&>(entries)[i].file;
        if (p != 0) {
            delete p;
        }
    }
}

// From src/Resources/0x004E4D90_CTlkTable_GetClassInfo.cpp
// FUNCTION: 0x004E4D90
void* CTlkTable::GetClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Resources/0x004E4E50_CTlkTable_HandleMessage_RimUnloadedMessage.cpp
// FUNCTION: 0x004E4E50
void CTlkTable::HandleMessage_RimUnloadedMessage(void* msg)
{
    UnloadFile((char*)msg + 4);
}

// From src/Resources/0x004E5160_CTlkTable_RegisterHandler_RimUnloadedMessage.cpp
// FUNCTION: 0x004E5160
void CTlkTable::RegisterHandler_RimUnloadedMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CTlkTable, RimUnloadedMessage, &CTlkTable::HandleMessage>* h;
    h = (Messages::Private::MemberFunctionMessageHandler<CTlkTable, RimUnloadedMessage, &CTlkTable::HandleMessage>*)::operator new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler<CTlkTable, RimUnloadedMessage, &CTlkTable::HandleMessage>::MemberFunctionMessageHandler(&CTlkTable::HandleMessage_RimUnloadedMessage);
    } else {
        h = 0;
    }
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0) {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RimUnloadedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((CTlkTable::GetClassInfo::s_guard & 1) == 0) {
        CTlkTable::GetClassInfo::s_guard = CTlkTable::GetClassInfo::s_guard | 1;
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        CTlkTable::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    ::MessageRegistry* reg = (::MessageRegistry*)this;
    reg->Register((unsigned int*)&CTlkTable::s_classInfo, (unsigned int*)&RimUnloadedMessage::s_classInfo, (unsigned int)h);
}

// From src/Resources/0x004E56E0 (ECDynArray<CTlkTable::TlkEntry>::InsertAt)
// FUNCTION: 0x004E56E0
template<> void ECBase::ECDynArray<CTlkTable::TlkEntry>::InsertAt(const CTlkTable::TlkEntry& value, unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}

// From src/Resources/0x004E5770_CTlkTable_HandleMessage_RimLoadedMessage.cpp
// FUNCTION: 0x004E5770
bool CTlkTable::HandleMessage_RimLoadedMessage(void* msg)
{
    TlkFile* f = ((TlkFile*)this)->Create(*(ECBase::ECString*)((char*)msg + 4));
    if (f != 0) {

        TlkEntry e; e.file = f; entries.push_back(e);
    }
    return true;
}

// From src/Resources/0x004E5810_CTlkTable_LoadFile.cpp
// FUNCTION: 0x004E5810
bool CTlkTable::LoadFile(const ECBase::ECString& stem, const ECBase::ECString& name, bool female)
{
 const char* text = "_f";
 if (!female) text = "";
 ECBase::ECString path = stem + name + text;
 Resources res = Resources::Find(path + ".tlk", DAT_00AF046C);
 if (res.State() == 2) {
  TlkFile* tlk = new TlkFile(stem);
  int size = res.Size();
  void* data = res.Data();
  tlk->data = data; tlk->size = size;
  TlkEntry entry;
  entry.file = tlk;
  entry.res = res;
  entry.female = female;
  entries.push_back(entry);
  return true;
 }
 return false;
}

// From src/Resources/0x004E5A80_CTlkTable_LoadTables.cpp
// FUNCTION: 0x004E5A80
bool CTlkTable::LoadTables(const ECBase::ECString& name)
{
    ECBase::ECString stem(name);
    ECBase::ECString lang = FUN_004C35F0(L"_", g_ClientOptions->langOption.GetAddress_0xC());

    if (!ECResMan::Manager()->HasResource(stem + lang + ".tlk")) {
        lang.Assign(L"_en-us");
    }

    if (!LoadFile(stem, lang, false)) {
        return false;
    }

    if (ECResMan::Manager()->HasResource(stem + lang + "_f.tlk") != false) {
        LoadFile(stem, lang, true);
    }

    return true;
}

// From src/Resources/0x004E5CF0_CTlkTable_SetGender.cpp
// FUNCTION: 0x004E5CF0
void CTlkTable::SetGender(bool female)
{
    for (unsigned int index = 0; index < entries.size(); ++index) {
        TlkEntry local = static_cast<const ECBase::ECDynArray<TlkEntry>&>(entries)[index];
        ECBase::ECString* text = &local.file->fileName; ECBase::ECString name(*text);
        if (local.female) {
            if (female == true) {
                entries.RemoveAt(index);
                entries.InsertAt(local, 0);
            }
        } else if (!female) {
            entries.RemoveAt(index);
            entries.InsertAt(local, 0);
        }
    }
}

// From src/Resources/0x004E5E40_CTlkTable_RegisterHandler_RimLoadedMessage.cpp
// FUNCTION: 0x004E5E40
void CTlkTable::RegisterHandler_RimLoadedMessage()
{
    RimLoadedHandler* h = (RimLoadedHandler*)::operator new(0x10);
    if (h) {
        void (CTlkTable::*f)(void*) = (void (CTlkTable::*)(void*))&CTlkTable::HandleMessage_RimLoadedMessage;
        h->RimLoadedHandler::MemberFunctionMessageHandler(f);
    } else {
        h = 0;
    }
    if ((RimLoadedMessage::GetType::s_guard & 1) == 0) {
        RimLoadedMessage::GetType::s_guard = RimLoadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RimLoadedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((CTlkTable::GetClassInfo::s_guard & 1) == 0) {
        CTlkTable::GetClassInfo::s_guard = CTlkTable::GetClassInfo::s_guard | 1;
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&s_classInfo, (unsigned int*)&RimLoadedMessage::s_classInfo, (unsigned int)h);
}

// From src/Resources/0x004E5EF0_CTlkTable_CTlkTable_constCTlkTable.cpp
// FUNCTION: 0x004E5EF0
CTlkTable::CTlkTable(const CTlkTable& other) : Messages::MessageObserver(other), unk1C(other.unk1C), unk20(other.unk20), entries(other.entries)
{
}

// From src/Resources/0x004E5F70_CTlkTable_Clone.cpp
// FUNCTION: 0x004E5F70
void* CTlkTable::Clone()
{
    return new CTlkTable(*this);
}

// From src/Resources/0x004E5FE0_CTlkTable_RegisterMessageHandlers.cpp
// FUNCTION: 0x004E5FE0
void CTlkTable::RegisterMessageHandlers()
{
    CTlkTable* self = (CTlkTable*)MessageRegistry::Get();
    self->RegisterHandler_RimLoadedMessage();
    self = (CTlkTable*)MessageRegistry::Get();
    self->RegisterHandler_RimUnloadedMessage();
}

// From src/Resources/0x004E6000_CTlkTable_RegisterClass.cpp
// FUNCTION: 0x004E6000
void CTlkTable::RegisterClass()
{
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    if (s_classInfo.unk0 == -1) {
        if ((Messages::MessageObserver::GetClassInfo::s_guard & 1) == 0) {
            Messages::MessageObserver::GetClassInfo::s_guard = Messages::MessageObserver::GetClassInfo::s_guard | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        CTlkTable::RegisterMessageHandlers();
    }
}

// From src/Resources/0x004E6060_CTlkTable_CTlkTable.cpp
// FUNCTION: 0x004E6060
CTlkTable::CTlkTable() : unk1C(0), unk20(0), entries(0)
{
    RegisterMessageHandlers();
}

// From src/Resources/0x005D64E0_CTlkTable_CreateGlobal.cpp
// FUNCTION: 0x005D64E0
void CTlkTable::CreateGlobal()
{
    g_tlkTable = new CTlkTable();
    {
        ECBase::ECString core(L"Core");
        g_tlkTable->LoadTables(&core);
    }
    if (EclipseGame::Get() != 0) {
        UnkC8Object* obj = EclipseGame::Get()->unkC8;
        if (obj != 0) {
            LocString s(0x63788);
            if (s.EnsureResolved() != 0) {
                char* txt = (char*)s.GetText();
                const wchar_t* lp;
                if (*(unsigned int*)(txt + 0x18) >= 8) {
                    lp = *(const wchar_t**)(txt + 4);
                } else {
                    lp = (const wchar_t*)(txt + 4);
                }
                SetWindowTextW((HWND)obj->vf10(), lp);
            }
        }
    }
}
