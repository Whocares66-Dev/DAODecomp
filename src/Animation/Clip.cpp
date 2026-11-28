#include "Clip.h"
#include "Gff4/TemplateView.h"

// FUNCTION: 0x007CFE70
const wchar_t *Clip::EventKey::GetString()
{
    Gff4::TemplateView view;
    const wchar_t *defaultValue = 0;
    void *field = GetTemplateView(&view)->GetFieldByIndex(3);
    return static_cast<const wchar_t *>(ReadStringPtr(field, &defaultValue));
}

// FUNCTION: 0x0080E360
unsigned int Clip::EventKey::GetId()
{
    Gff4::TemplateView view;
    unsigned int defaultValue = 0;
    unsigned int *field = static_cast<unsigned int *>(GetTemplateView(&view)->GetFieldByIndex(1));
    return ReadDword(field, &defaultValue);
}

// FUNCTION: 0x00815950
unsigned int Clip::EventKey::GetTarget()
{
    struct
    {
        unsigned int defaultValue;
        Gff4::TemplateView view;
    } lookup;
    lookup.defaultValue = 0;
    void *field = GetTemplateView(&lookup.view)->GetFieldByIndex(2);
    return ReadDword(static_cast<unsigned int *>(field), &lookup.defaultValue);
}
