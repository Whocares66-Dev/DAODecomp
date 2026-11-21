// Candidate for 0x00A583F0 RIMTreeManager::SendRimLoaded. Check: python tools/daocheck.py <this file>

#include "RimLoadedMessage.h"  // verified class header (tools/adopt.py)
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



class RIMTreeManager : public Messages::Observable {
public:
    virtual ~RIMTreeManager();
    void SendRimLoaded(void* rimName);
};

// FUNCTION: 0x00A583F0
void RIMTreeManager::SendRimLoaded(void* rimName)
{
    RimLoadedMessage msg(*(const std::wstring*)rimName);
    NotifyObservers(&msg);
}
