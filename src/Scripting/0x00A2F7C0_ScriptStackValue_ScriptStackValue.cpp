// Candidate for 0x00A2F7C0 ScriptStackValue::~ScriptStackValue.

class CVirtualMachineStack {
public:
    void FreeCellValue(int type, void **cell);
};

class ScriptStackValue {
public:
    int tag;
    void *value;
    CVirtualMachineStack *owner;
    ~ScriptStackValue();
};

// FUNCTION: 0x00A2F7C0
ScriptStackValue::~ScriptStackValue()
{
    if (owner != 0) {
        owner->FreeCellValue(tag, &value);
    }
}
