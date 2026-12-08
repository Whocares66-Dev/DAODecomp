#pragma once
// ConversationFile: the view of a conversation's GFF4 (CONV V0.1) image that
// Conversation keeps at +0x20 (data, size). Size 0x8: Conversation::dlgData
// +0x20 and dlgSize +0x24 are followed by ownerId at +0x28; every method is
// called with ecx = &Conversation::dlgData (Conversation::~Conversation
// 0x007F0F50 passes it to EndPlotTest/EndPlotFlag/EndPlotGuid/
// EndScriptParameter/EndScript), and reads the pair through
// Gff4::ImageView::GetRootStructReader (0x004D5360). Non-virtual, no RTTI.
#include <stddef.h>
#include "Gff4/ImageView.h"

class LocString;

class ConversationFile : public Gff4::ImageView
{
  public:
    ConversationFile(void *image, unsigned int length) : Gff4::ImageView(image, length)
    {
    }
    const wchar_t *EndPlotGuid();                        // 0x007EEF90
    const wchar_t *EndScript();                          // 0x007EF010
    int EndPlotFlag();                                   // 0x007EF190
    bool EndPlotTest();                                  // 0x007EF210
    int EndScriptParameter();                            // 0x007EF290
    unsigned int LineChildCount(unsigned int line);      // 0x007EF5B0
    const unsigned int *LineChildren(unsigned int line); // 0x007EF610
    const wchar_t *LineCondPlotGuid(unsigned int line);  // 0x007EF6B0
    int LineCondPlotFlag(unsigned int line);             // 0x007EF740
    unsigned char LineCondPlotTest(unsigned int line);   // 0x007EF7D0
    Gff4::StructReader *GetLine(Gff4::StructReader *out, unsigned int index); // 0x0068D840
    LocString GetLineText(unsigned int line);                                 // 0x007EF520

    // data (+0x0, the GFF4 image; null or smaller than 0x1D bytes is not a conversation, checked by
    // ~Conversation) and size (+0x4) are the Gff4::ImageView base's.
};
typedef char ConversationFile_size[sizeof(ConversationFile) == 0x8 ? 1 : -1];
