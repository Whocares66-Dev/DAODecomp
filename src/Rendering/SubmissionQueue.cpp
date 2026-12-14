#include "PCH/GraphicsPCH.h"
#include "Renderer/SubmissionQueue.h"

#include "Renderer/SubmissionQueueProgram.h"
#include "Renderer/SubmissionQueueNULL.h"

// FUNCTION: 0x0046D170
Renderer::SubmissionQueue::SubmissionQueue(int type) : kind(type)
{
}

// FUNCTION: 0x0046D190
Renderer::SubmissionQueue::~SubmissionQueue()
{
}

// FUNCTION: 0x0046D1A0
Renderer::SubmissionQueue *Renderer::SubmissionQueue::Create(int type)
{
    switch (type)
    {
    case 0:
        return new Renderer::SubmissionQueueNULL();
    case 1:
        return new Renderer::SubmissionQueueProgram();
    }
    return 0;
}
