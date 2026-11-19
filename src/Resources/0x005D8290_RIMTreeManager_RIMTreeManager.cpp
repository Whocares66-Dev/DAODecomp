namespace std {
template<class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class RIMTree;

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* arg);
    int observers;
};
}

class RIMTreeManager : public Messages::Observable {
public:
    virtual ~RIMTreeManager();
    RIMTree* rootTree;                      // +0x8
    std::vector<RIMTree*> loadedTrees;      // +0xC
    std::vector<RIMTree*> loadingTrees;     // +0x1C
    std::vector<RIMTree*> queuedTrees;      // +0x2C
    std::vector<RIMTree*> unloadingTrees;   // +0x3C
    float unloadTimer;                      // +0x4C
    std::vector<RIMTree*> childTrees;       // +0x50
    void Clear();
};

// FUNCTION: 0x005D8290
RIMTreeManager::~RIMTreeManager()
{
    Clear();
}
