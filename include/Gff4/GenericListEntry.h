#pragma once

namespace Gff4
{
// One element of a GFF V4.0 generic list, after the list's count word (ListPtr::list): the element's 16-bit type id
// and the offset of its data, 8 bytes apart (ModelHierarchyReader 0x0058FAC0 reads word [list + 4 + 8i] and dword
// [list + 8 + 8i]; ConversationFile::GetLine 0x0068D840 and the Cutscene actor loader 0x007DFC60 the same).
struct GenericListEntry
{
    unsigned short type; // +0x0
    unsigned short flags; // +0x2, bit 14 marks a struct in WriteModelChildEntry
    int offset;          // +0x4
};
} // namespace Gff4
