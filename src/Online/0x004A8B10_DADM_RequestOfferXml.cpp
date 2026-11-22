#include "HttpManager.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T>
class deque {
public:
    void push_back(unsigned int* value);
    int unk[9];
};
}

namespace Online {
class XMLAttributesPair {
public:
    ~XMLAttributesPair();
    char pad0[0xc8];
};

class HttpRequest : public XMLAttributesPair {
public:
    HttpRequest(unsigned int type, bool withDefaults);
};
}



class OnlineFeatures {
public:
    int pad0[0x6d28 / 4];
    HttpManager* httpManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class DADM {
public:
    void RequestOfferXml();
    void ClearOfferEntries();
    int pad0[0x168 / 4];
    std::deque<unsigned int> queue;  // +0x168
};

// FUNCTION: 0x004A8B10
void DADM::RequestOfferXml()
{
    ClearOfferEntries();
    EclipseGame* game = EclipseGame::Get();
    OnlineFeatures* features = game->GetOnlineFeatures();
    HttpManager* mgr = features->httpManager;
    Online::HttpRequest req(0xb, true);
    if (mgr != 0) {
        mgr->QueueRequest(&req);
    }
}
