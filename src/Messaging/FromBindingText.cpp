// The original translation unit of the object 0x007957D0..0x00795930 (Messages::FromBindingText).

#include "PCH/GUIPCH.h"
#include "ECBase/ECString.h"
#include "Messages/Message.h"
#include "Messages/DataStream.h"
#include "Messages/InputStringDataStream.h"
#include "Messages/MessageFactoryRegistry.h"

namespace Messages
{
BindingTextRegistry *GetBindingTextRegistry();
} // namespace Messages

// FUNCTION: 0x007957D0
Messages::Message *Messages::FromBindingText(const ECBase::ECString &text)
{
    InputStringDataStream stream;
    stream.SetText(text);
    ECBase::ECString name;
    DataStream *input = &stream;
    input->ReadString(&name);
    name = EnsureMessageSuffix(name);
    BindingTextRegistry *factory = GetBindingTextRegistry();
    const wchar_t *content = name.c_str();
    unsigned int hash = Crc32Wide(content, name.size());
    Message *result = factory->CreateByHash(hash);
    if (result != 0)
    {
        result->Read(&stream);
    }
    return result;
}
