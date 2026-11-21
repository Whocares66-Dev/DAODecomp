// Candidate for 0x00A58480 RIMTreeManager::SendRimUnloaded.

#include "RimUnloadedMessage.h"  // verified class header (tools/adopt.py)
#include "Messages/IObservable.h"  // verified class header (tools/adopt.py)
namespace std {

}

namespace Messages {



class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*observer);
    virtual void RemoveObserver(void*observer);
    virtual void NotifyObservers(void*arg);
    int observers;
};
}



namespace Stub {
void DestroyMessage_WString_0x4();
}

class RIMTreeManager : public Messages::Observable {
public:
    virtual ~RIMTreeManager();
    void SendRimUnloaded(const std::wstring& rimName);
};

// FUNCTION: 0x00A58480
void RIMTreeManager::SendRimUnloaded(const std::wstring& rimName)
{
    RimUnloadedMessage msg(rimName);
    this->NotifyObservers(&msg);
}
