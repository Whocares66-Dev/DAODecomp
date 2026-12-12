#pragma once
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"

namespace Gff4
{
// GetOffsetFirstRefAt (0x00A2AEE0) writes the file, offset and template.
// WriteVertexDeclarators (0x0057FBE0) stores this result at esp+0x24
// and keeps a separate live allocation offset at esp+0x30.
struct FlatListRef
{
    FlatFile *file;     // +0x0
    int offset;         // +0x4
    unsigned int index; // +0x8

    void GetElement(FlatRef &ref, unsigned int i, TemplateView &view)
    {
        ref.Set(file, index, file->GetTemplateView(&view, index)->GetStructSize() * i + offset + 4);
    }

    FlatRef *GetStructListElement(FlatRef *out, unsigned int i); // 0x00569220
    void SetStringElement(unsigned int i, const wchar_t *text);  // 0x0056C5F0
    unsigned int GetCount();
};
} // namespace Gff4
