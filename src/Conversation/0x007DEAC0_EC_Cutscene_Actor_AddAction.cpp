namespace std {
template <class T>
class vector {
public:
    void push_back(const T& value);
    int pad[4];
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* AddAction(void* reader);
    void* CreateAction(void* reader);

    char pad0[0x518];
    std::vector<void*> actions;
};
}
}

// FUNCTION: 0x007DEAC0
void* EC::Cutscene::Actor::AddAction(void* reader)
{
    void* action = CreateAction(reader);
    reader = action;
    if (action != 0) {
        actions.push_back(reader);
    }
    return action;
}
