#include "OnlineFeatures.h"
#include "Fesl/TxnPacket.h"

// FUNCTION: 0x00477EB0
void OnlineFeatures::FormatFeslResultError(void *response, int)
{
    const Fesl::TxnPacket *result = static_cast<const Fesl::TxnPacket *>(response);
    if (result->HasError())
    {
        ECBase::ECString error = GetFeslErrorText(result->GetStatus(), 0, 0);
    }
}
