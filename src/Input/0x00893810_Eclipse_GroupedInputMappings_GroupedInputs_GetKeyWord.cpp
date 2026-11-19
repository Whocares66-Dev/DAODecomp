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
