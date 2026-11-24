#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"
#include "Gff4/TemplateView.h"

// FUNCTION: 0x004DAAA0
Gff4::BlockRef Gff4::RootedFile::GetRootRef()
{
    TemplateView view;
    GetTemplateViewRef(&view, 0);
    return BlockRef(rootBlock, 0, TypeWord(view.GetLabel()));
}
