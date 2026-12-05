// The original translation unit of the object 0x004E45D0..0x004E4990 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

extern const int DAT_00AF0464;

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
