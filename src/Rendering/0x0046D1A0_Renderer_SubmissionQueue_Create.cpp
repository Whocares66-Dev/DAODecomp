namespace Renderer {
class SubmissionQueue {
public:
    static void * Create(int type);
};

class SubmissionQueueNULL {
public:
    SubmissionQueueNULL();
    int pad0[0x30 / 4];
};

class SubmissionQueueProgram {
public:
    SubmissionQueueProgram();
    int pad0[0x58 / 4];
};
}

// FUNCTION: 0x0046D1A0
void * Renderer::SubmissionQueue::Create(int type)
{
    switch (type) {
    case 0:
        return new Renderer::SubmissionQueueNULL();
    case 1:
        return new Renderer::SubmissionQueueProgram();
    }
    return 0;
}
