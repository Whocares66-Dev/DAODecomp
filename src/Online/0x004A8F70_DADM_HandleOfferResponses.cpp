#include "DADM/PacketBuffer.h"
#include "VC8VectorAccess.h"
#include "HttpManager.h"

// FUNCTION: 0x004A8F70
void DADM::HandleOfferResponses(ECBase::ECDynArray<OnlineRec24>* responses)
{
    if (responses != 0) {
        int count;
        if (VC8VectorFirst(*(responses)) == 0) {
            count = 0;
        } else {
            count = VC8VectorLast(*(responses)) - VC8VectorFirst(*(responses));
        }
        for (int i = count - 1; i >= 0; i--) {
            if (responses->GetOrDefault(i)->id == 0xb) {
                if (ParseOfferXmlQueryResponse(&responses->GetOrDefault(i)->payload) && unk15a != 0) {
                    AddRequestsForOfferEntries();
                }
                responses->RemoveAt(i);
            }
        }
    }
}
