#include "PCH/ResourcesPCH.h"
#include "CTlkTable.h"
#include <intrin.h>
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "ECResMan/ResMan.h"
#include "Resource.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "RimLoadedMessage.h"
#include "RimUnloadedMessage.h"
#include "CClientOptions.h"

unsigned int RimLoadedMessage::GetType::s_guard;
unsigned int RimUnloadedMessage::GetType::s_guard;

Messages::ClassInfo CTlkTable::s_classInfo = {-1, 0};

extern CClientOptions *g_ClientOptions;

extern const bool DAT_00AF1110 = false;
extern const bool DAT_00AF1111 = true;

extern const int DAT_00AF0464;
extern const unsigned int DAT_00AF046C;

extern CTlkTable *g_tlkTable;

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

inline Messages::ClassInfo *CTlkTable::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(Messages::MessageObserver::StaticClassInfo())
}

template <>
void ECBase::ECDynArray<CTlkTable::TlkEntry>::InsertAt(const CTlkTable::TlkEntry &value, unsigned int index);

template <> void ECBase::ECDynArray<CTlkTable::TlkEntry>::RemoveAt(unsigned int index);

typedef std::vector<CTlkTable::TlkEntry> TlkEntries;

// FUNCTION: 0x004E4230
void *RimLoadedMessage::GetType()
{
    if ((RimLoadedMessage::GetType::s_guard & 1) == 0)
    {
        RimLoadedMessage::GetType::s_guard = RimLoadedMessage::GetType::s_guard | 1;
        {
            if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
            {
                Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
                Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
            }
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x004E4270
void *RimUnloadedMessage::GetType()
{
    if ((RimUnloadedMessage::GetType::s_guard & 1) == 0)
    {
        RimUnloadedMessage::GetType::s_guard = RimUnloadedMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x004E4300
inline __declspec(noinline) unsigned Gff4::StructReader::ReadDword(void *field, unsigned *value)
{
    if (field)
    {
        unsigned buf[2];
        StructReader *s = this;
        unsigned *q = s->GetQword_0x0(buf);
        ImageHeader *image = reinterpret_cast<ImageHeader *>(*q);
        char *data = reinterpret_cast<char *>(image) + image->dataBase;
        return ReadDwordAt(data, static_cast<Field *>(field)->offset + static_cast<unsigned int>(dataPtr - data));
    }
    return *value;
}

// FUNCTION: 0x004E4430
unsigned int Gff4::StructReader::ReadDwordById(unsigned int fieldId, unsigned int *value)
{
    Gff4::TemplateView buf;
    Field *field = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadDword(field, value);
}

// The by-value overload: the same code, folded with GetTemplateView(void *) by the linker (/OPT:ICF).
Gff4::TemplateView Gff4::StructReader::GetTemplateView()
{
    struct Q
    {
        int lo, hi;
    } q;
    TemplateView view;
    ((ImageView *)GetQword_0x0((unsigned int *)&q))->GetTemplateView(&view, typeIndex);
    return view;
}

// Folded with 0x00880550 (copies the first two dwords into out).
unsigned int *Gff4::StructReader::GetQword_0x0(unsigned int *out)
{
    unsigned int *__restrict dst = out;
    dst[0] = reinterpret_cast<unsigned int>(image);
    dst[1] = imageSize;
    return dst;
}

// FUNCTION: 0x004E45D0
TlkFile::TlkFile(ECBase::ECString name) : data(0), size(0)
{
    fileName = name;
}

// FUNCTION: 0x004E46E0
TlkFile *TlkFile::Create(ECBase::ECString path)
{
    TlkFile *result = 0;
    Resource *res = ECResMan::Manager()->FindResource((path + ".tlk"), DAT_00AF0464, (void *)0, false);
    if (res != 0 && res->UpdateLoadState() == 2)
    {
        result = new TlkFile(path);
        int length = res->length;
        result->data = res->GetBuffer();
        result->size = length;
    }
    return result;
}

static __forceinline unsigned int ReadDwordInline(Gff4::StructReader &entry, unsigned int fieldId,
                                                  unsigned int *fallback)
{
    Gff4::TemplateView entryTemplate;
    Gff4::Field *keyField = entry.GetTemplateView(&entryTemplate)->FindFieldById(fieldId);
    return entry.ReadDword(keyField, fallback);
}

static __forceinline void *ReadStringPtrInline(Gff4::StructReader &entry, unsigned int fieldId, void *fallback)
{
    Gff4::TemplateView stringTemplate;
    Gff4::Field *stringField = entry.GetTemplateView(&stringTemplate)->FindFieldById(fieldId);
    return entry.ReadStringPtr(stringField, fallback);
}

// FUNCTION: 0x004E47F0
void *TlkFile::FindString(unsigned int key)
{
    Gff4::ListReader list;
    Gff4::StructReader root;

    reinterpret_cast<Gff4::ImageView *>(this)->GetRootStructReader(&root);
    Gff4::Field *listField;
    {
        Gff4::TemplateView rootTemplate;
        listField = root.GetTemplateView(&rootTemplate)->FindFieldById(0x4a39);
    }
    if (listField != 0)
    {
        int fieldOffset = listField->offset;
        int listOffset = *reinterpret_cast<const int *>(root.dataPtr + fieldOffset);
        if (listOffset != -1)
        {
            unsigned int elementType = static_cast<unsigned short>(listField->typeWord);
            char *data = (char *)root.image + root.image->dataBase;
            list.imageAddress = reinterpret_cast<unsigned int>(root.image);
            list.base = data + listOffset;
            list.imageSize = root.imageSize;
            list.elementType = elementType;
            if (list.base != 0)
            {
                unsigned int count = *list.first;
                _ReadWriteBarrier();
                unsigned int hash = key * 0x8000 + ~key;
                hash = ((hash >> 12) ^ hash) * 5;
                hash = ((hash >> 4) ^ hash) * 0x809;
                unsigned int firstSlot = ((hash >> 16) ^ hash) % count;
                unsigned int slot = firstSlot;
                {
                    union {
                        unsigned int stringRef;
                        const wchar_t *stringPtr;
                    } fallback;
                    fallback.stringRef = 0;
                    unsigned int entryKey;
                    do
                    {
                        entryKey = ReadDwordInline(list.GetStructElement(slot), 0x4a3a, &fallback.stringRef);
                        if (entryKey == key)
                        {
                            fallback.stringPtr = 0;
                            return ReadStringPtrInline(list.GetStructElement(slot), 0x4a3b, &fallback.stringPtr);
                        }
                        if (entryKey == 0xffffffff)
                            break;
                        slot = (slot + 1) % count;
                    } while (slot != firstSlot);
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x004E4950
template <>
std::vector<CTlkTable::TlkEntry>::pointer std::vector<CTlkTable::TlkEntry>::_Ufill(pointer _Ptr, size_type _Count,
                                                                                   const CTlkTable::TlkEntry &_Val)
{
    _STDEXT unchecked_uninitialized_fill_n(_Ptr, _Count, _Val, this->_Alval);
    return (_Ptr + _Count);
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

// FUNCTION: 0x004E4A20 std::vector<CTlkTable::TlkEntry>::_Destroy
// FUNCTION: 0x004E4A50 std::vector<CTlkTable::TlkEntry>::_Tidy
// FUNCTION: 0x004E4AA0 std::vector<CTlkTable::TlkEntry>::erase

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

template <> ECBase::ECDynArray<CTlkTable::TlkEntry>::~ECDynArray()
{
}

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

// FUNCTION: 0x004E4D90
inline Messages::ClassInfo *CTlkTable::GetClassInfo()
{
    return StaticClassInfo();
}

// Entry through the secondary Observer base adjusts this by eight bytes.
// FUNCTION: 0x004E4DD0 [thunk]:CTlkTable::`vector deleting destructor'

// FUNCTION: 0x004E4E10
template <> void std::vector<CTlkTable::TlkEntry>::clear()
{
    erase(begin(), end());
}

// FUNCTION: 0x004E4E50
bool CTlkTable::HandleMessage_RimUnloadedMessage(const RimUnloadedMessage &msg)
{
    return UnloadFile(*(const ECBase::ECString *)&msg.name);
}

// FUNCTION: 0x004E4E60 std::vector<CTlkTable::TlkEntry>::_Insert_n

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
    ((MessageRegistry *)this)->Register(CTlkTable::StaticClassInfo(), &RimUnloadedMessage::s_classInfo, h);
}

// FUNCTION: 0x004E5210 CTlkTable::`scalar deleting destructor'

// FUNCTION: 0x004E5230
template <>
std::vector<CTlkTable::TlkEntry>::iterator std::vector<CTlkTable::TlkEntry>::insert(iterator _Where,
                                                                                    const CTlkTable::TlkEntry &_Val)
{
    size_type _Off = size() == 0 ? 0 : _Where - begin();
    _Insert_n(_Where, (size_type)1, _Val);
    return (begin() + _Off);
}

// FUNCTION: 0x004E52E0
template <> void std::vector<CTlkTable::TlkEntry>::resize(size_type _Newsize, CTlkTable::TlkEntry _Val)
{
    if (size() < _Newsize)
        _Insert_n(end(), _Newsize - size(), _Val);
    else if (_Newsize < size())
        erase(begin() + _Newsize, end());
}
// FUNCTION: 0x004E5400
template <>
std::vector<CTlkTable::TlkEntry> &std::vector<CTlkTable::TlkEntry>::operator=(
    const std::vector<CTlkTable::TlkEntry> &_Right)
{
    if (this != &_Right)
    {
        if (_Right.size() == 0)
            clear();
        else if (_Right.size() <= size())
        {
            pointer _Ptr = _STDEXT unchecked_copy(_Right._Myfirst, _Right._Mylast, _Myfirst);
            _Destroy(_Ptr, _Mylast);
            _Mylast = _Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            pointer _Ptr = _Right._Myfirst + size();
            _STDEXT unchecked_copy(_Right._Myfirst, _Ptr, _Myfirst);
            _Mylast = _Ucopy(_Ptr, _Right._Mylast, _Mylast);
        }
        else
        {
            if (_Myfirst != 0)
            {
                _Destroy(_Myfirst, _Mylast);
                this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
            }
            if (_Buy(_Right.size()))
                _Mylast = _Ucopy(_Right._Myfirst, _Right._Mylast, _Myfirst);
        }
    }
    return (*this);
}

// FUNCTION: 0x004E5570
template <> void std::vector<CTlkTable::TlkEntry>::push_back(const CTlkTable::TlkEntry &_Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

template <> inline std::vector<CTlkTable::TlkEntry>::vector() : _Mybase(), _Myfirst(0), _Mylast(0), _Myend(0)
{
}

// FUNCTION: 0x004E5610
template <> ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray(const ECDynArray &other)
{
    static_cast<std::vector<CTlkTable::TlkEntry> &>(*this).operator=(other);
}

// FUNCTION: 0x004E5670
template <> ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count, CTlkTable::TlkEntry());
    }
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
    ECBase::ECString lang = L"_" + *g_ClientOptions->attr118.GetValueAddress();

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
    ((MessageRegistry *)this)->Register(CTlkTable::StaticClassInfo(), &RimLoadedMessage::s_classInfo, h);
}

// FUNCTION: 0x004E5EF0
CTlkTable::CTlkTable(const CTlkTable &other)
    : Messages::MessageObserver(other), tlkFlag(other.tlkFlag), reserved20(other.reserved20), entries(other.entries)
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
void CTlkTable::RegisterClass()
{
    CTlkTable::StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        Messages::MessageObserver::StaticClassInfo();
        CTlkTable::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x004E6060
CTlkTable::CTlkTable() : tlkFlag(0), reserved20(0), entries(0)
{
    RegisterMessageHandlers();
}
