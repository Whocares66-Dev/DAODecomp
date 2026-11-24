#include "WideStringStream.h"

// FUNCTION: 0x0050F440
WideStringStream* WideStringStream::ResetWideStringStream(ECBase::ECString text)
{
    stream.clear();
    std::wostream& os = stream;
    text.WriteTo(os);
    return this;
}
