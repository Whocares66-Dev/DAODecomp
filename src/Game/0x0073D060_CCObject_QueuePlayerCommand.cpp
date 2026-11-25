// Candidate for 0x0073D060 CCObject::QueuePlayerCommand.

#include "CCObject.h"

// FUNCTION: 0x0073D060
void CCObject::QueuePlayerCommand(int a, int b, int c)
{
    QueueNewCommand(a, b, c, 0, 1, -1, 1);
}
