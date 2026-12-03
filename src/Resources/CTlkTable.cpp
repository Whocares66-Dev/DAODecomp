#include "CTlkTable.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Stub.h"
#include "EclipseGame.h"
#include <LocString.h>

Messages::ClassInfo CTlkTable::s_classInfo = {-1, 0};

extern CClientOptions *g_ClientOptions;
extern const unsigned int DAT_00AF046C;
extern CTlkTable *g_tlkTable;
// The exe inlines both: a Stub store of zero, and a call to Release.
inline Resources::Resources()
{
    ((Stub *)this)->ClearDword_0x0();
}
inline Resources::~Resources()
{
    Release();
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<CTlkTable, RimLoadedMessage, &CTlkTable::HandleMessage>
    RimLoadedHandler;
typedef Messages::Private::MemberFunctionMessageHandler<CTlkTable, RimUnloadedMessage, &CTlkTable::HandleMessage>
    RimUnloadedHandler;
struct HandlerPointer
{
    void *address;
    int adjustment;
};
template <> inline RimLoadedHandler::MemberFunctionMessageHandler()
{
    union {
        bool (CTlkTable::*method)(const RimLoadedMessage &);
        void *address;
    } fn;
    fn.method = &CTlkTable::HandleMessage_RimLoadedMessage;
    HandlerPointer value = {fn.address, 0};
    *reinterpret_cast<HandlerPointer *>(&handlerFn) = value;
}
template <> inline RimUnloadedHandler::MemberFunctionMessageHandler()
{
    union {
        bool (CTlkTable::*method)(const RimUnloadedMessage &);
        void *address;
    } fn;
    fn.method = &CTlkTable::HandleMessage_RimUnloadedMessage;
    HandlerPointer value = {fn.address, 0};
    *reinterpret_cast<HandlerPointer *>(&handlerFn) = value;
}

inline Messages::ClassInfo *CTlkTable::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::MessageObserverClassInfo())
}

// FUNCTION: 0x004E4D90
inline Messages::ClassInfo *CTlkTable::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x004E4990
bool CTlkTable::GetString(unsigned int strref, ECBase::ECString *out, int unused)
{
    for (unsigned int i = 0; i < entries.size(); ++i)
    {
        const TlkEntry &e = static_cast<const ECBase::ECDynArray<TlkEntry> &>(entries)[i];
        const wchar_t *pw = (const wchar_t *)e.file->FindString(strref);
        if (pw)
        {
            out->Assign(pw);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x004E4B10
template <> void ECBase::ECDynArray<CTlkTable::TlkEntry>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size())
        this->erase(this->begin() + index, this->begin() + index + 1);
}

// FUNCTION: 0x004E4BD0
bool CTlkTable::UnloadFile(const ECBase::ECString &name)
{
    for (unsigned index = 0; index < entries.size(); ++index)
    {
        TlkFile *file = static_cast<const ECBase::ECDynArray<TlkEntry> &>(entries)[index].file;
        if (file && file->fileName == name)
        {
            delete file;
            entries.RemoveAt(index);
            --index;
        }
    }
    return true;
}

// Entry through the secondary Observer base adjusts this by eight bytes.
// FUNCTION: 0x004E4DD0 [thunk]:CTlkTable::`vector deleting destructor'
// FUNCTION: 0x004E5210 CTlkTable::`scalar deleting destructor'

// FUNCTION: 0x004E4CA0
CTlkTable::~CTlkTable()
{
    for (unsigned i = 0; i < entries.size(); ++i)
    {
        TlkFile *p = static_cast<const ECBase::ECDynArray<TlkEntry> &>(entries)[i].file;
        if (p != 0)
        {
            delete p;
        }
    }
}

// FUNCTION: 0x004E4E50
bool CTlkTable::HandleMessage_RimUnloadedMessage(const RimUnloadedMessage &msg)
{
    return UnloadFile(*(const ECBase::ECString *)&msg.name);
}

// FUNCTION: 0x004E5160
void CTlkTable::RegisterHandler_RimUnloadedMessage()
{
    RimUnloadedHandler *h = new RimUnloadedHandler();
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0)
    {
        RimUnloadedMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RimUnloadedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)CTlkTable::StaticClassInfo(), (unsigned int *)&RimUnloadedMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x004E56E0
template <> void ECBase::ECDynArray<CTlkTable::TlkEntry>::InsertAt(const CTlkTable::TlkEntry &value, unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}

// FUNCTION: 0x004E5770
bool CTlkTable::HandleMessage_RimLoadedMessage(const RimLoadedMessage &msg)
{
    TlkFile *f = ((TlkFile *)this)->Create(*(const ECBase::ECString *)&msg.rimName);
    if (f != 0)
    {
        TlkEntry e;
        e.file = f;
        entries.push_back(e);
    }
    return true;
}

// FUNCTION: 0x004E5810
bool CTlkTable::LoadFile(const ECBase::ECString &stem, const ECBase::ECString &name, bool female)
{
    const char *text = "_f";
    if (!female)
        text = "";
    ECBase::ECString path = stem + name + text;
    Resources res = Resources::Find(path + ".tlk", DAT_00AF046C);
    if (res.State() == 2)
    {
        TlkFile *tlk = new TlkFile(stem);
        int size = res.Size();
        void *data = res.Data();
        tlk->data = data;
        tlk->size = size;
        TlkEntry entry;
        entry.file = tlk;
        entry.res = res;
        entry.female = female;
        entries.push_back(entry);
        return true;
    }
    return false;
}

// FUNCTION: 0x004E5A80
bool CTlkTable::LoadTables(const ECBase::ECString &name)
{
    ECBase::ECString stem(name);
    ECBase::ECString lang =
        L"_" + *static_cast<const ECBase::ECString *>(((Stub *)((char *)g_ClientOptions + 0x118))->GetAddress_0xC());

    if (!ECResMan::Manager()->HasResource(stem + lang + ".tlk"))
    {
        lang.Assign(L"_en-us");
    }

    if (!LoadFile(stem, lang, false))
    {
        return false;
    }

    if (ECResMan::Manager()->HasResource(stem + lang + "_f.tlk") != false)
    {
        LoadFile(stem, lang, true);
    }

    return true;
}

// FUNCTION: 0x004E5CF0
void CTlkTable::SetGender(bool female)
{
    for (unsigned int index = 0; index < entries.size(); ++index)
    {
        TlkEntry local = static_cast<const ECBase::ECDynArray<TlkEntry> &>(entries)[index];
        ECBase::ECString *text = &local.file->fileName;
        ECBase::ECString name(*text);
        if (local.female)
        {
            if (female == true)
            {
                entries.RemoveAt(index);
                entries.InsertAt(local, 0);
            }
        }
        else if (!female)
        {
            entries.RemoveAt(index);
            entries.InsertAt(local, 0);
        }
    }
}

// FUNCTION: 0x004E5E40
void CTlkTable::RegisterHandler_RimLoadedMessage()
{
    RimLoadedHandler *h = new RimLoadedHandler();
    if ((RimLoadedMessage::GetType::s_guard & 1) == 0)
    {
        RimLoadedMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RimLoadedMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)CTlkTable::StaticClassInfo(), (unsigned int *)&RimLoadedMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x004E5EF0
CTlkTable::CTlkTable(const CTlkTable &other)
    : Messages::MessageObserver(other), unk1C(other.unk1C), reserved20(other.reserved20), entries(other.entries)
{
}

// FUNCTION: 0x004E5F70
Messages::MessageObserver *CTlkTable::Clone()
{
    return new CTlkTable(*this);
}

// FUNCTION: 0x004E5FE0
void CTlkTable::RegisterMessageHandlers()
{
    CTlkTable *self = (CTlkTable *)MessageRegistry::Get();
    self->RegisterHandler_RimLoadedMessage();
    self = (CTlkTable *)MessageRegistry::Get();
    self->RegisterHandler_RimUnloadedMessage();
}

// FUNCTION: 0x004E6000
int CTlkTable::RegisterClass()
{
    CTlkTable::StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        SmartData::MessageObserverClassInfo();
        // the exe tail-calls it and returns whatever it leaves in eax
        typedef int (CTlkTable::*Handlers)();
        return (this->*reinterpret_cast<Handlers>(&CTlkTable::RegisterMessageHandlers))();
    }
    // the exe's version returns nothing: eax still holds the last class-info
    // address it loaded
    return (int)&Messages::MessageReceiver::s_classInfo;
}

// FUNCTION: 0x004E6060
CTlkTable::CTlkTable() : unk1C(0), reserved20(0), entries(0)
{
    RegisterMessageHandlers();
}

// FUNCTION: 0x005D64E0
void __fastcall CTlkTable::CreateGlobal(CClientExoApp *)
{
    g_tlkTable = new CTlkTable();
    {
        ECBase::ECString core(L"Core");
        g_tlkTable->LoadTables(core);
    }
    if (EclipseGame::Get() != 0)
    {
        Eclipse::IPlatform *obj = EclipseGame::Get()->platform;
        if (obj != 0)
        {
            LocString s(0x63788);
            if (s.EnsureResolved() != 0)
            {
                char *txt = (char *)s.GetText();
                const wchar_t *lp;
                if (*(unsigned int *)(txt + 0x18) >= 8)
                {
                    lp = *(const wchar_t **)(txt + 4);
                }
                else
                {
                    lp = (const wchar_t *)(txt + 4);
                }
                SetWindowTextW((HWND)obj->vf10(), lp);
            }
        }
    }
}

typedef std::vector<CTlkTable::TlkEntry> TlkEntries;

// FUNCTION: 0x004E4950 std::vector<CTlkTable::TlkEntry>::_Ufill
template CTlkTable::TlkEntry *TlkEntries::_Ufill(pointer, size_type, const CTlkTable::TlkEntry &);

// FUNCTION: 0x004E4A20 std::vector<CTlkTable::TlkEntry>::_Destroy
template void TlkEntries::_Destroy(pointer, pointer);

// FUNCTION: 0x004E4A50 std::vector<CTlkTable::TlkEntry>::_Tidy
template void TlkEntries::_Tidy();

// FUNCTION: 0x004E4AA0 std::vector<CTlkTable::TlkEntry>::erase
template TlkEntries::iterator TlkEntries::erase(iterator);

// FUNCTION: 0x004E4E10 std::vector<CTlkTable::TlkEntry>::clear
template void TlkEntries::clear();

// FUNCTION: 0x004E4E60 std::vector<CTlkTable::TlkEntry>::_Insert_n
template void TlkEntries::_Insert_n(iterator, size_type, const CTlkTable::TlkEntry &);

// FUNCTION: 0x004E5230 std::vector<CTlkTable::TlkEntry>::insert
template TlkEntries::iterator TlkEntries::insert(iterator, const CTlkTable::TlkEntry &);

// FUNCTION: 0x004E52E0 std::vector<CTlkTable::TlkEntry>::resize
template void TlkEntries::resize(size_type, CTlkTable::TlkEntry);

// FUNCTION: 0x004E5400 std::vector<CTlkTable::TlkEntry>::operator=
template TlkEntries &TlkEntries::operator=(const TlkEntries &);

// FUNCTION: 0x004E5570 std::vector<CTlkTable::TlkEntry>::push_back
template void TlkEntries::push_back(const CTlkTable::TlkEntry &);

// FUNCTION: 0x004E5610 ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray
template ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray(const ECBase::ECDynArray<CTlkTable::TlkEntry> &);

// FUNCTION: 0x004E5670 ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray
template ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray(unsigned int);
