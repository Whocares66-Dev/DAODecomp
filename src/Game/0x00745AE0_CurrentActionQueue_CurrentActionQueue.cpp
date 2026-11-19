namespace std {
template<class T>
struct list {
    list(int allocator);
};
}

class CurrentActionQueue {
public:
    CurrentActionQueue();
    int command;
    unsigned char clearedWhileRunning;
    int running;
    std::list<int> subActions;
};

// FUNCTION: 0x00745AE0
CurrentActionQueue::CurrentActionQueue() : subActions(0)
{
    command = 0;
    clearedWhileRunning = 0;
    running = 0;
}
