namespace Core {
template<class T>
struct ListQueue {
    ListQueue(int allocator);
};
}

class CurrentActionQueue {
public:
    CurrentActionQueue();
    int command;
    unsigned char clearedWhileRunning;
    int running;
    Core::ListQueue<int> subActions;
};

// FUNCTION: 0x00745AE0
CurrentActionQueue::CurrentActionQueue() : subActions(0)
{
    command = 0;
    clearedWhileRunning = 0;
    running = 0;
}

