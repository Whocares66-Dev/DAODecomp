#include "PCH/ResourcesPCH.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"

// The by-value overload: the same code, folded with FlatRef::GetTemplateView(void *) by the linker (/OPT:ICF).
Gff4::TemplateView Gff4::FlatRef::GetTemplateView()
{
    TemplateView view;
    file->GetTemplateView(&view, index);
    return view;
}
