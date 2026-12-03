// The original translation unit of the object 0x004E45D0..0x004E4990 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

// FUNCTION: 0x004E47F0
void *TlkFile::FindString(unsigned int key)
{
    Gff4::ListReader list;
    Gff4::StructReader root;

    reinterpret_cast<Gff4::ImageView *>(this)->GetRootStructReader(&root);
    Gff4::Field *listField;
    {
        Gff4::TemplateView rootTemplate;
        listField = static_cast<Gff4::Field *>(
            reinterpret_cast<Gff4::TemplateView *>(root.GetTemplateView(&rootTemplate))->FindFieldById(0x4a39));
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
                unsigned int count = *reinterpret_cast<const unsigned int *>(list.base);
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
                        {
                            Gff4::StructReader element;
                            Gff4::StructReader *entry =
                                (list.*reinterpret_cast<Gff4::StructReader *(Gff4::ListReader::*)(Gff4::StructReader *,
                                                                                                  unsigned int)>(
                                           &Gff4::ListReader::GetStructElement))(&element, slot);
                            Gff4::TemplateView entryTemplate;
                            Gff4::Field *keyField = static_cast<Gff4::Field *>(
                                reinterpret_cast<Gff4::TemplateView *>(entry->GetTemplateView(&entryTemplate))
                                    ->FindFieldById(0x4a3a));
                            entryKey =
                                entry->ReadDword(reinterpret_cast<unsigned int *>(keyField), &fallback.stringRef);
                        }
                        if (entryKey == key)
                        {
                            fallback.stringPtr = 0;
                            Gff4::TemplateView stringTemplate;
                            Gff4::StructReader element;
                            Gff4::StructReader *entry =
                                (list.*reinterpret_cast<Gff4::StructReader *(Gff4::ListReader::*)(Gff4::StructReader *,
                                                                                                  unsigned int)>(
                                           &Gff4::ListReader::GetStructElement))(&element, slot);
                            Gff4::Field *stringField = static_cast<Gff4::Field *>(
                                reinterpret_cast<Gff4::TemplateView *>(entry->GetTemplateView(&stringTemplate))
                                    ->FindFieldById(0x4a3b));
                            return entry->ReadStringPtr(stringField, &fallback.stringPtr);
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
