
namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputs {
public:
    int pad0[0x44];
    unsigned int keyWord0;
    unsigned int keyWord1;
    int* GetKeyWord(int* out, int slot);
};
}
}

namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputMappings : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};
}
}

// From src/Input/0x00893810_Eclipse_GroupedInputMappings_GroupedInputs_GetKeyWord.cpp
// FUNCTION: 0x00893810
int* Eclipse::GroupedInputMappings::GroupedInputs::GetKeyWord(int* out, int slot)
{
    if (slot == 0) {
        *out = (int)this->keyWord0;
        return out;
    }
    *out = (int)this->keyWord1;
    return out;
}

// From src/Input/0x00895310_Eclipse_GroupedInputMappings_RegisterClass.cpp
// FUNCTION: 0x00895310
void Eclipse::GroupedInputMappings::GroupedInputMappings::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
