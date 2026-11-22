// StructReader.h embeds partial declarations of the two view classes.
#define ImageView StructReaderImageView
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"
#undef TemplateView
#undef ImageView
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"

class ConversationFile {
public:
    const wchar_t* EndPlotGuid();
};

// FUNCTION: 0x007EEF90
const wchar_t* ConversationFile::EndPlotGuid()
{
    Gff4::StructReader root;
    reinterpret_cast<Gff4::ImageView*>(this)->GetRootStructReader(&root);
    Gff4::TemplateView tv;
    Gff4::Field* fd = static_cast<Gff4::Field*>(reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(&tv))->FindFieldById(0x2ee3));
    Gff4::StructReader sub = root.GetStructField(fd);
    if (sub.dataPtr != 0) {
        const wchar_t* def = L"";
        void* fd2 = reinterpret_cast<Gff4::TemplateView*>(sub.GetTemplateView(&tv))->FindFieldById(0x300c);
        return static_cast<const wchar_t*>(sub.ReadStringPtr(fd2, &def));
    }
    return L"";
}
