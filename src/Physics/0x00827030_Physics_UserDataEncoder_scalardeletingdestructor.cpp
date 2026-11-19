void __cdecl operator delete(void*);

class NXU_userNotify {
public:
    virtual ~NXU_userNotify();
};

namespace Physics {
class UserDataEncoder : public NXU_userNotify {
public:
    virtual ~UserDataEncoder();
    UserDataEncoder* ScalarDelete(unsigned char flags);
};
}

// FUNCTION: 0x00827030
Physics::UserDataEncoder* Physics::UserDataEncoder::ScalarDelete(unsigned char flags)
{
    this->UserDataEncoder::~UserDataEncoder();
    if (flags & 1)
        operator delete(this);
    return this;
}
