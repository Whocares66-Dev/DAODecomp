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
    const wchar_t *EndPlotGuid();                                              // 0x007EEF90
    const wchar_t *EndScript();                                                // 0x007EF010
    int EndPlotFlag();                                                         // 0x007EF190
    unsigned char EndPlotTest();                                               // 0x007EF210
    int EndScriptParameter();                                                  // 0x007EF290
    unsigned int LineChildCount(unsigned int line);                            // 0x007EF5B0
    const unsigned int *LineChildren(unsigned int line);                       // 0x007EF610
    const wchar_t *LineCondPlotGuid(unsigned int line);                        // 0x007EF6B0
    int LineCondPlotFlag(unsigned int line);                                   // 0x007EF740
    unsigned char LineCondPlotTest(unsigned int line);                         // 0x007EF7D0
    Gff4::StructReader GetLine(unsigned int index);                            // 0x0068D840
    LocString GetLineText(unsigned int line);                                  // 0x007EF520
    int HasConvHeader();                                                       // 0x007EF150
    unsigned int GetStartingListCount();                                       // 0x007EF4C0
    bool IsLineAmbient(unsigned int line);                                     // 0x007EF660
    const wchar_t *GetLineConditionScript(unsigned int line);                  // 0x007EF850
    int GetLineConditionScriptParameter(unsigned int line);                    // 0x007EF8E0
    const wchar_t *GetLineActionPlotGuid(unsigned int line);                   // 0x007EF970
    int GetLineActionPlotFlag(unsigned int line);                              // 0x007EFA00
    unsigned char GetLineActionPlotTest(unsigned int line);                    // 0x007EFA90
    const wchar_t *GetLineActionScript(unsigned int line);                     // 0x007EFB10
    int GetLineActionScriptParameter(unsigned int line);                       // 0x007EFBA0
    bool LineHasCut(int line);                                                 // 0x007EFC30
    bool IsLineSkip(int line);                                                 // 0x007EFC70
    void GetLineCut(Gff4::StructReader *out, unsigned int line);               // 0x007EFCC0
    const wchar_t *GetLineCutResRef(unsigned int line);                        // 0x007EFD80
    bool GetLineStageAtCurrentLocation(unsigned int line);                     // 0x007EFE40
    unsigned int GetLineActiveCount(unsigned int line);                        // 0x007EFE90
    const wchar_t *GetLineActiveKeyTag(unsigned int line, unsigned int index); // 0x007EFEF0
    int GetLineActiveValueTag(unsigned int line, unsigned int index);          // 0x007EFF80

    // data (+0x0, the GFF4 image; null or smaller than 0x1D bytes is not a conversation, checked by
    // ~Conversation) and size (+0x4) are the Gff4::ImageView base's.
};
