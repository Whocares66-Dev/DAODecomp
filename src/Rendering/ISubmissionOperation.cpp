#include "../../include/Renderer/ISubmissionOperation.h"

namespace std {
class wstring;
}

namespace Renderer {
class SODistanceSort : public ISubmissionOperation {
public:
    SODistanceSort(int farthest) throw();
    int unkC;
};
}

namespace Renderer {
class SOMaterialSort : public ISubmissionOperation {
public:
    SOMaterialSort() throw();
};
}

namespace Renderer {
class SOSemanticOverride : public ISubmissionOperation {
public:
    SOSemanticOverride(wchar_t* semantic);
    int unkC[3];
};
}

namespace Renderer {
class SOMaterialObjectInstanceOverride : public ISubmissionOperation {
public:
    SOMaterialObjectInstanceOverride(const std::wstring* materialObject, const std::wstring* unused, const std::wstring* semantic);
    int unkC[2];
};
}

namespace Renderer {
class SOFBEffectEventTrigger : public ISubmissionOperation {
public:
    SOFBEffectEventTrigger(int kind, int event) throw();
    int unkC;
};
}

namespace Renderer {
class SOFBEffectStage : public ISubmissionOperation {
public:
    SOFBEffectStage(wchar_t* a, wchar_t* b);
    int unkC[3];
};
}

namespace Renderer {
class SOSMStartPartition : public ISubmissionOperation {
public:
    SOSMStartPartition(int partition) throw();
    int unkC;
};
}

namespace Renderer {
class SOSMStopPartition : public ISubmissionOperation {
public:
    SOSMStopPartition() throw();
};
}

namespace Renderer {
class SOSMBlurPartition : public ISubmissionOperation {
public:
    SOSMBlurPartition(int partition) throw();
    int unkC;
};
}

namespace Renderer {
class SOSMBindBackbuffer : public ISubmissionOperation {
public:
    SOSMBindBackbuffer() throw();
};
}

namespace Renderer {
class SOSMResetInvisibles : public ISubmissionOperation {
public:
    SOSMResetInvisibles() throw();
};
}

namespace Renderer {
class SOSMRenderFadedSpeedTrees : public ISubmissionOperation {
public:
    SOSMRenderFadedSpeedTrees() throw();
};
}

// From src/Rendering/0x0046F0E0_Renderer_ISubmissionOperation_ISubmissionOperation.cpp
// FUNCTION: 0x0046F0E0
Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

// From src/Rendering/0x0046F100_Renderer_ISubmissionOperation_ISubmissionOperation.cpp
// FUNCTION: 0x0046F100
Renderer::ISubmissionOperation::~ISubmissionOperation() {}

// From src/Rendering/0x004718E0_Renderer_ISubmissionOperation_Create.cpp
// FUNCTION: 0x004718E0
Renderer::ISubmissionOperation* Renderer::ISubmissionOperation::Create(int type, void* a, void* b, void* c)
{
    
    ISubmissionOperation* result = 0;
    int const& operation = type;
    switch (operation) {
    case 3:
        result = new SOSemanticOverride((wchar_t*)a);
        break;
    case 4:
        result = new SOMaterialObjectInstanceOverride((const std::wstring*)a, (const std::wstring*)b, (const std::wstring*)c);
        break;
    case 5:
        result = new SOFBEffectEventTrigger((int)a, (int)b);
        break;
    case 6:
        result = new SOFBEffectStage((wchar_t*)a, (wchar_t*)b);
        break;
    case 0:
        result = new SODistanceSort(0);
        break;
    case 1:
        result = new SODistanceSort(1);
        break;
    case 2:
        result = new SOMaterialSort();
        break;
    case 7:
        result = new SOSMStartPartition((int)a);
        break;
    case 8:
        result = new SOSMStopPartition();
        break;
    case 9:
        result = new SOSMBlurPartition((int)a);
        break;
    case 0xa:
        result = new SOSMBindBackbuffer();
        break;
    case 0xb:
        result = new SOSMResetInvisibles();
        break;
    case 0xc:
        result = new SOSMRenderFadedSpeedTrees();
        break;
    }
    return result;
}
