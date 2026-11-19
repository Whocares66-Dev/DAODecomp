// Candidate for 0x0073D060 CCObject::QueuePlayerCommand.

class CCObject {
public:
    void QueueNewCommand(int a, int b, int c, int d, int e, int f, int g);
    void QueuePlayerCommand(int a, int b, int c);
};

// FUNCTION: 0x0073D060
void CCObject::QueuePlayerCommand(int a, int b, int c)
{
    QueueNewCommand(a, b, c, 0, 1, -1, 1);
}
