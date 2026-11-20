extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
struct OnlineRec24 {
    int id;
    int status;
    int payload[7];
};

template<class T> class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    void RemoveAt(unsigned int index);
    int pad0;
    T* first;
    T* last;
    static T s_default;
};
}

class DADM {
public:
    bool ParseOfferXmlQueryResponse(void* xmlText);
    void AddRequestsForOfferEntries();
    void HandleOfferResponses(ECBase::ECDynArray<ECBase::OnlineRec24>* responses);
    char pad0[0x15a];
    unsigned char unk15a;
};

// FUNCTION: 0x004A8F70
void DADM::HandleOfferResponses(ECBase::ECDynArray<ECBase::OnlineRec24>* responses)
{
    if (responses != 0) {
        int count;
        if (responses->first == 0) {
            count = 0;
        } else {
            count = responses->last - responses->first;
        }
        for (int i = count - 1; i >= 0; i--) {
            if (responses->At(i)->id == 0xb) {
                if (ParseOfferXmlQueryResponse(&responses->At(i)->payload) && unk15a != 0) {
                    AddRequestsForOfferEntries();
                }
                responses->RemoveAt(i);
            }
        }
    }
}
