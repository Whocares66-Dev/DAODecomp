#include <intrin.h>
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)
#define StructReader ListElementReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#undef StructReader
#undef ImageView
#define Field ReaderField
#define TemplateView ReaderTemplateView
#define ImageView ReaderImageView
#define ListReader ReaderList
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

#undef Field
#undef TemplateView
#undef ImageView
#undef ListReader

class TlkFile {
public:
    Gff4::ImageView view;
    const wchar_t* FindString(unsigned int key);
};

// FUNCTION: 0x004E47F0
const wchar_t* TlkFile::FindString(unsigned int key)
{
    Gff4::ListReader list;
    Gff4::StructReader root;

    view.GetRootStructReader(&root);
    Gff4::Field* listField;
    {
        Gff4::TemplateView rootTemplate;
        listField = static_cast<Gff4::Field*>(reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(&rootTemplate))->FindFieldById(0x4a39));
    }
    if (listField != 0) {
        int fieldOffset = listField->unk08;
        int listOffset = *reinterpret_cast<const int*>(root.dataPtr + fieldOffset);
        if (listOffset != -1) {
            unsigned int elementType = static_cast<unsigned short>(listField->typeWord);
            char* data = (char*)root.image + root.image->dataBase;
            list.unk4 = reinterpret_cast<unsigned int>(root.image);
            list.base = data + listOffset;
            list.unk8 = root.imageSize;
            list.unkC = elementType;
            if (list.base != 0) {
                unsigned int count = *reinterpret_cast<const unsigned int*>(list.base);
                _ReadWriteBarrier();
                unsigned int hash = key * 0x8000 + ~key;
                hash = ((hash >> 12) ^ hash) * 5;
                hash = ((hash >> 4) ^ hash) * 0x809;
                unsigned int firstSlot = ((hash >> 16) ^ hash) % count;
                unsigned int slot = firstSlot;
                {
                    union {
                        unsigned int stringRef;
                        const wchar_t* stringPtr;
                    } fallback;
                    fallback.stringRef = 0;
                    unsigned int entryKey;
                    do {
                        {
                            Gff4::StructReader element;
                            Gff4::StructReader* entry = (list.*reinterpret_cast<Gff4::StructReader* (Gff4::ListReader::*)(Gff4::StructReader*, unsigned int)>(&Gff4::ListReader::GetStructElement))(&element, slot);
                            Gff4::TemplateView entryTemplate;
                            Gff4::Field* keyField = static_cast<Gff4::Field*>(reinterpret_cast<Gff4::TemplateView*>(entry->GetTemplateView(&entryTemplate))->FindFieldById(0x4a3a));
                            entryKey = entry->ReadDword(reinterpret_cast<unsigned int*>(keyField), &fallback.stringRef);
                        }
                        if (entryKey == key) {
                            fallback.stringPtr = 0;
                            Gff4::TemplateView stringTemplate;
                            Gff4::StructReader element;
                            Gff4::StructReader* entry = (list.*reinterpret_cast<Gff4::StructReader* (Gff4::ListReader::*)(Gff4::StructReader*, unsigned int)>(&Gff4::ListReader::GetStructElement))(&element, slot);
                            Gff4::Field* stringField = static_cast<Gff4::Field*>(reinterpret_cast<Gff4::TemplateView*>(entry->GetTemplateView(&stringTemplate))->FindFieldById(0x4a3b));
                            return static_cast<const wchar_t*>(entry->ReadStringPtr(stringField, &fallback.stringPtr));
                        }
                        if (entryKey == 0xffffffff) break;
                        slot = (slot + 1) % count;
                    } while (slot != firstSlot);
                }
            }
        }
    }
    return 0;
}
