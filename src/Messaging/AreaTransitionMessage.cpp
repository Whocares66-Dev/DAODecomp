#include "PCH/GUIPCH.h"
#include "AreaTransitionMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo AreaTransitionMessage::s_classInfo = {-1, 0};
unsigned int AreaTransitionMessage::GetType::s_guard;

// FUNCTION: 0x00775D50
void AreaTransitionMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadString(&fromAreaTag);
    input->ReadUInt32(&toPinIndex);
}
