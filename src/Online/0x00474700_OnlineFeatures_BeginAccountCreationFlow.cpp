// Candidate for 0x00474700 OnlineFeatures::BeginAccountCreationFlow.

void* FUN_0041E260();

class AccountCreationTarget {
public:
    virtual void vfunc00();
    virtual void vfunc04();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual void vfunc14();
    virtual void vfunc18();
    virtual void vfunc1C();
    virtual void vfunc20();
    virtual void vfunc24();
    virtual void vfunc28();
    virtual void vfunc2C();
    virtual void vfunc30();
    virtual void vfunc34();
    virtual void BeginAccountCreation();
};

class OnlineFeatures {
public:
    void BeginAccountCreationFlow();
};

// FUNCTION: 0x00474700
void OnlineFeatures::BeginAccountCreationFlow()
{
    AccountCreationTarget* target = (AccountCreationTarget*)FUN_0041E260();
    target->BeginAccountCreation();
}
