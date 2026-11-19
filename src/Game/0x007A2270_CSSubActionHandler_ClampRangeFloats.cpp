class CDataArrays {
public:
    float GetFloat(unsigned int index);
    void SetFloat(unsigned int index, float value);
};

class CSSubActionHandler {
public:
    static void __stdcall ClampRangeFloats(void *data);
};

// FUNCTION: 0x007A2270
void __stdcall CSSubActionHandler::ClampRangeFloats(void *data)
{
    CDataArrays *arrays = (CDataArrays *)data;
    float local_4 = arrays->GetFloat(0);
    float fVar1 = arrays->GetFloat(1);
    if (local_4 < 0.0f) {
        local_4 = 0.0f;
        arrays->SetFloat(0, 0.0f);
    }
    if (fVar1 < 0.0f) {
        fVar1 = 0.0f;
        arrays->SetFloat(1, fVar1);
    }
    if (fVar1 > local_4) {
        arrays->SetFloat(0, fVar1);
    }
}
