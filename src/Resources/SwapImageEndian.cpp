#include <vector>
#include "Endian.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"

// The bit vector constructs its word storage out of line at 0x00A2B430.
template __declspec(noinline) std::vector<unsigned int>::vector(size_type, const unsigned int &);

namespace Gff4
{
void SwapStructEndian(ImageView image, TypeWord type, unsigned int offset, std::vector<bool> &visited);
void SwapImageEndian(void *image, unsigned int size);
} // namespace Gff4

// FUNCTION: 0x00A2B900
void Gff4::SwapImageEndian(void *image, unsigned int size)
{
    ImageView view(image, size);
    int dataBase = static_cast<ImageHeader *>(view.data)->dataBase;
    unsigned int dataSize = view.size - dataBase;
    std::vector<bool> visited(dataSize);
    SwapStructEndian(view, TypeWord(0x40000000), 0, visited);

    ImageHeader *header = static_cast<ImageHeader *>(view.data);
    for (unsigned int templateIndex = 0; templateIndex < header->words[5]; ++templateIndex)
    {
        TemplateView layout;
        view.GetTemplateView(&layout, templateIndex);
        for (unsigned int fieldIndex = 0; fieldIndex < static_cast<unsigned int>(layout.GetFieldCount()); ++fieldIndex)
        {
            static_cast<Field *>(layout.GetFieldByIndex(fieldIndex))->SwapEndian();
        }

        TemplateRecord *record = layout.record;
        Endian::SwapUInt32(&record->fieldCount);
        Endian::SwapUInt32(&record->unk8);
        Endian::SwapUInt32(&record->structSize);
    }

    Endian::SwapUInt32(&header->words[5]);
    Endian::SwapUInt32(&header->dataBase);
}
