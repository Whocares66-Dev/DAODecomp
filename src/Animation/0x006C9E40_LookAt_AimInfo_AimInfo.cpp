// Candidate for 0x006C9E40 LookAt::AimInfo::~AimInfo.

namespace ECMemory {
void operator_delete(void* p);
}

namespace LookAt {
class AimInfo {
public:
    char pad0[4];
    void* buffer;
    ~AimInfo();
};
}

// FUNCTION: 0x006C9E40
LookAt::AimInfo::~AimInfo()
{
    if (buffer != 0) {
        ECMemory::operator_delete(buffer);
        buffer = 0;
    }
}
