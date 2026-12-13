#include "PCH/ResourcesPCH.h"
#include "CTlkTable.h"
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
#include <string.h>

Messages::ClassInfo CTlkTable::s_classInfo = {-1, 0};

extern CClientOptions *g_ClientOptions;

extern const bool DAT_00AF1110 = false;
extern const bool DAT_00AF1111 = true;

extern const int DAT_00AF0464;
extern const unsigned int DAT_00AF046C;

extern CTlkTable *g_tlkTable;

inline Messages::ClassInfo *CTlkTable::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(Messages::MessageObserver::StaticClassInfo())}

// FUNCTION: 0x00ACED50 `dynamic initializer for 'ECBase::ECDynArray<CTlkTable::TlkEntry>::s_default''
// FUNCTION: 0x00AD5860 `dynamic atexit destructor for 'ECBase::ECDynArray<CTlkTable::TlkEntry>::s_default''

// FUNCTION: 0x004E4220 CTlkTable::TlkEntry::~TlkEntry

// FUNCTION: 0x004E4230
Messages::ClassInfo *RimLoadedMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x004E4270
Messages::ClassInfo *RimUnloadedMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x004E4300 Gff4::StructReader::ReadDword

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
    ImageView q;
    TemplateView view;
    GetQword_0x0(&q)->GetTemplateView(&view, typeIndex);
    return view;
}

// Folded with 0x00880550 (copies the first two dwords into out).
Gff4::ImageView *Gff4::StructReader::GetQword_0x0(ImageView *out)
{
    ImageView *__restrict dst = out;
    dst->data = image;
    dst->size = imageSize;
    return dst;
}

// FUNCTION: 0x004E45D0
TlkFile::TlkFile(ECBase::ECString name) : image(0, 0)
{
    fileName = name;
}

// FUNCTION: 0x004E46E0
TlkFile *CTlkTable::Create(ECBase::ECString path)
{
    TlkFile *result = 0;
    Resource *res = ECResMan::Manager()->FindResource((path + ".tlk"), DAT_00AF0464, 0, false);
    if (res != 0 && res->UpdateLoadState() == 2)
    {
        result = new TlkFile(path);
        int length = res->length;
        result->image = Gff4::ImageView(res->GetBuffer(), length);
    }
    return result;
}

static inline unsigned int ReadDwordInline(Gff4::StructReader &entry, unsigned int fieldId, unsigned int *fallback)
{
    Gff4::TemplateView entryTemplate;
    Gff4::Field *keyField = entry.GetTemplateView(&entryTemplate)->FindFieldById(fieldId);
    return entry.ReadDword(keyField, fallback);
}

static inline const wchar_t *ReadStringPtrInline(Gff4::StructReader &entry, unsigned int fieldId,
                                                 const wchar_t **fallback)
{
    Gff4::TemplateView stringTemplate;
    Gff4::Field *stringField = entry.GetTemplateView(&stringTemplate)->FindFieldById(fieldId);
    return entry.ReadStringPtr(stringField, fallback);
}

// FUNCTION: 0x004E47F0
const wchar_t *TlkFile::FindString(unsigned int key)
{
    Gff4::ListReader list;
    Gff4::StructReader root;

    image.GetRootStructReader(&root);
    Gff4::Field *listField;
    {
        Gff4::TemplateView rootTemplate;
        listField = root.GetTemplateView(&rootTemplate)->FindFieldById(0x4a39);
    }
    if (listField != 0)
    {
        int listOffset;
        memcpy(&listOffset, root.dataPtr + listField->offset, sizeof(listOffset));
        if (listOffset != -1)
        {
            unsigned int elementType = static_cast<unsigned short>(listField->typeWord);
            char *data = root.image->Data();
            list.image = root.image;
            list.base = data + listOffset;
            list.imageSize = root.imageSize;
            list.elementType = elementType;
            if (list.base != 0)
            {
                unsigned int count = Gff4::ListCount(list);
                unsigned int hash = key * 0x8000 + ~key;
                hash = ((hash >> 12) ^ hash) * 5;
                hash = ((hash >> 4) ^ hash) * 0x809;
                unsigned int firstSlot = ((hash >> 16) ^ hash) % count;
                unsigned int slot = firstSlot;
                {
                    unsigned int entryKey;
                    do
                    {
                        unsigned int defaultKey = 0;
                        entryKey = ReadDwordInline(list.GetStructElement(slot), 0x4a3a, &defaultKey);
                        if (entryKey == key)
                        {
                            const wchar_t *defaultString = 0;
                            return ReadStringPtrInline(list.GetStructElement(slot), 0x4a3b, &defaultString);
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

// FUNCTION: 0x004E4950 std::vector<CTlkTable::TlkEntry>::_Ufill

// FUNCTION: 0x004E4990
bool CTlkTable::GetString(unsigned int strref, ECBase::ECString *out, int unused)
{
    for (unsigned int i = 0; i < entries.size(); ++i)
    {
        const TlkEntry &e = entries[i];
        const wchar_t *pw = e.file->FindString(strref);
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

// FUNCTION: 0x004E4B10 ECBase::ECDynArray<CTlkTable::TlkEntry>::RemoveAt

// FUNCTION: 0x004E4BD0
bool CTlkTable::UnloadFile(const ECBase::ECString &name)
{
    for (unsigned index = 0; index < entries.size(); ++index)
    {
        TlkFile *file = entries[index].file;
        if (file && file->fileName == name)
        {
            delete file;
            entries.RemoveAt(index);
            --index;
        }
    }
    return true;
}

// FUNCTION: 0x004E4CA0
CTlkTable::~CTlkTable()
{
    for (unsigned i = 0; i < entries.size(); ++i)
    {
        TlkFile *p = entries[i].file;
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

// FUNCTION: 0x004E4E10 std::vector<CTlkTable::TlkEntry>::clear

// FUNCTION: 0x004E4E50
bool CTlkTable::HandleMessage(const RimUnloadedMessage &msg)
{
    return UnloadFile(msg.name);
}

// FUNCTION: 0x004E4E60 std::vector<CTlkTable::TlkEntry>::_Insert_n

// FUNCTION: 0x004E5210 CTlkTable::`scalar deleting destructor'

// FUNCTION: 0x004E5230 std::vector<CTlkTable::TlkEntry>::insert

// FUNCTION: 0x004E52E0 std::vector<CTlkTable::TlkEntry>::resize
// FUNCTION: 0x004E5400 std::vector<CTlkTable::TlkEntry>::operator=

// FUNCTION: 0x004E5570 std::vector<CTlkTable::TlkEntry>::push_back

// FUNCTION: 0x004E5610 ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray(const ECBase::ECDynArray<CTlkTable::TlkEntry> &)

// FUNCTION: 0x004E5670 ECBase::ECDynArray<CTlkTable::TlkEntry>::ECDynArray(unsigned int)

// FUNCTION: 0x004E56E0 ECBase::ECDynArray<CTlkTable::TlkEntry>::InsertAt

// FUNCTION: 0x004E5770
bool CTlkTable::HandleMessage(const RimLoadedMessage &msg)
{
    TlkFile *f = Create(msg.rimName);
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
        tlk->image = Gff4::ImageView(data, size);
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
    ECBase::ECString lang = L"_" + *g_ClientOptions->locale.GetValueAddress();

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
        TlkEntry local = entries[index];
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

// FUNCTION: 0x004E5160 MessageRegistry::RegisterHandler<CTlkTable,RimUnloadedMessage,{CTlkTable::HandleMessage,0}>

// FUNCTION: 0x004E5E40 MessageRegistry::RegisterHandler<CTlkTable,RimLoadedMessage,{CTlkTable::HandleMessage,0}>

// FUNCTION: 0x004E5FE0
void CTlkTable::RegisterMessageHandlers()
{
    MessageRegistry::Get()->RegisterHandler<CTlkTable, RimLoadedMessage, &CTlkTable::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<CTlkTable, RimUnloadedMessage, &CTlkTable::HandleMessage>();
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
