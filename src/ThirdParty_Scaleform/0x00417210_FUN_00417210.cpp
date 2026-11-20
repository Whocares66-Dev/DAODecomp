class FUN_00417030_Type {
public:
    int GetDifference();
};

class GSemaphoreWaitableIncrement {
public:
    int pad0;
    FUN_00417030_Type* field_4;
    int field_8;
    bool vfunction2_for_GAcquireInterface();
};

// FUNCTION: 0x00417210
bool GSemaphoreWaitableIncrement::vfunction2_for_GAcquireInterface() {
    if (field_4 == 0) {
        return false;
    }
    int difference = field_4->GetDifference();
    return difference >= field_8;
}
