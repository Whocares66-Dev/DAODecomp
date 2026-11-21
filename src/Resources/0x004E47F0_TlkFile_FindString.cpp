#include <intrin.h>

namespace Gff4 {
struct Field {
    unsigned id;
    unsigned short type, flags;
    unsigned offset;
};

class TemplateView {
public:
    int pad[4];
    Field* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* image;
    int imageSize;
    int typeIndex;
    char* dataPtr;
    TemplateView* GetTemplateView(TemplateView* out);
    unsigned int ReadDword(Field* field, const unsigned int& fallback);
    const wchar_t* ReadStringPtr(Field* field, const wchar_t* const& fallback);
};

class ListReader {
public:
    char* dataPtr;
    void* image;
    int imageSize;
    unsigned int typeIndex;
    StructReader* GetStructElement(StructReader* out, unsigned int index);
};

class ImageView {
public:
    void* data;
    unsigned int size;
    StructReader* GetRootStructReader(StructReader* out);
};
}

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
        listField = root.GetTemplateView(&rootTemplate)->FindFieldById(0x4a39);
    }
    if (listField != 0) {
        int fieldOffset = listField->offset;
        int listOffset = *reinterpret_cast<const int*>(root.dataPtr + fieldOffset);
        if (listOffset != -1) {
            unsigned int elementType = listField->type;
            char* data = (char*)root.image + *(int*)((char*)root.image + 0x18);
            list.image = root.image;
            list.dataPtr = data + listOffset;
            list.imageSize = root.imageSize;
            list.typeIndex = elementType;
            if (list.dataPtr != 0) {
                unsigned int count = *reinterpret_cast<const unsigned int*>(list.dataPtr);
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
                            Gff4::StructReader* entry = list.GetStructElement(&element, slot);
                            Gff4::TemplateView entryTemplate;
                            Gff4::Field* keyField = entry->GetTemplateView(&entryTemplate)->FindFieldById(0x4a3a);
                            entryKey = entry->ReadDword(keyField, fallback.stringRef);
                        }
                        if (entryKey == key) {
                            fallback.stringPtr = 0;
                            Gff4::TemplateView stringTemplate;
                            Gff4::StructReader element;
                            Gff4::StructReader* entry = list.GetStructElement(&element, slot);
                            Gff4::Field* stringField = entry->GetTemplateView(&stringTemplate)->FindFieldById(0x4a3b);
                            return entry->ReadStringPtr(stringField, fallback.stringPtr);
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
