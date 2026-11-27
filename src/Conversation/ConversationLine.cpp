#include "ConversationLine.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"        // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"

// From src/Conversation/0x006EB600_ConversationLine_ConversationLine.cpp
// FUNCTION: 0x006EB600
ConversationLine::~ConversationLine() {}

// From src/Conversation/0x006ECFE0_ConversationLine_ConversationLine.cpp
// FUNCTION: 0x006ECFE0
ConversationLine::ConversationLine(unsigned int speaker_name_strref,
                                   unsigned int line_strref)
    : attr58(speaker_name_strref), attr68(line_strref),
      attr78(*(bool *)&speaker_name_strref = false) {
  AddNamedMember(L"Speaker", &attr58);
  AddNamedMember(L"Line", &attr68);
  AddNamedMember(L"Player", &attr78);
}

// From src/Conversation/0x006ED1C0_ConversationLine_ConversationLine.cpp
// FUNCTION: 0x006ED1C0
ConversationLine::ConversationLine(unsigned int line_strref)
    : SmartData::SmartObject(), attr58(0u), attr68(line_strref),
      attr78(*(bool *)&line_strref = true) {
  AddNamedMember(L"Speaker", &attr58);
  AddNamedMember(L"Line", &attr68);
  AddNamedMember(L"Player", &attr78);
}

// FUNCTION: 0x007F0050
void ConversationLine::GetAnimation(unsigned int index) {
  Conversation *dlgData = (Conversation *)((char *)this + 0x20);
  unsigned int value = 0;
  int line[4];
  int view[4];
  Gff4::StructReader *reader =
      (Gff4::StructReader *)dlgData->GetLine(line, index);
  Gff4::Field *field = reader->GetTemplateView(view)->FindFieldById(0x2fb5);
  reader->ReadDword((unsigned int *)field, &value);
}

// FUNCTION: 0x007F00A0
bool ConversationLine::GetRevertAnim(unsigned int param_2) {
  Conversation *dlgData = (Conversation *)((char *)this + 0x20);
  unsigned char local_21 = 0;
  int local_20[4];
  int local_10[4];
  Gff4::StructReader *reader =
      (Gff4::StructReader *)dlgData->GetLine(local_20, param_2);
  void *field = ((Gff4::TemplateView *)reader->GetTemplateView(local_10))
                    ->FindFieldById(0x2fb9);
  unsigned char v = reader->ReadByte(field, &local_21);
  return v != 0;
}
