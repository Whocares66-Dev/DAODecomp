#include "Clip.h"
#include "Gff4/TemplateView.h"

// FUNCTION: 0x0080E360
unsigned int Clip::EventKey::GetId()
{
    Gff4::TemplateView view;
    unsigned int defaultValue = 0;
    unsigned int *field = static_cast<unsigned int *>(GetTemplateView(&view)->GetFieldByIndex(1));
    return ReadDword(field, &defaultValue);
}
