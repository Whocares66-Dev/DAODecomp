// Constructs conversation attributes, registers their names, and binds the object token.
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

class Response;
class GameModeDialog;

class ConversationData : public SmartData::SmartObject {
public:
    ConversationData(const ConversationData& src);
    SmartData::Attribute<ECBase::ECString> npcLine;                                                          // +0x58
    SmartData::Attribute<ECBase::ECString> picture;                                                          // +0x80
    SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup> responses;    // +0xA8
    SmartData::Attribute<bool> responsesReady;                                                               // +0xC4
    SmartData::Attribute<bool> hasVO;                                                                        // +0xD4
    GameModeDialog* owner;                                                                                   // +0xE4
};

// FUNCTION: 0x006903F0
ConversationData::ConversationData(const ConversationData& src)
    : SmartObject(),
      npcLine(src.npcLine),
      picture(ECBase::ECString()),
      responses(src.responses),
      responsesReady(src.responsesReady),
      hasVO(src.hasVO)
{
    owner = src.owner;
    AddNamedMember(L"NPCLine", &npcLine);
    AddNamedMember(L"Responses", &responses);
    AddNamedMember(L"ResponsesReady", &responsesReady);
    AddNamedMember(L"HasVO", &hasVO);
}
