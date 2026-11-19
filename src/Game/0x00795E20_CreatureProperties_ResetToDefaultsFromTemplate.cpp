// Candidate for 0x00795E20 CreatureProperties::ResetToDefaultsFromTemplate. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CreatureProperties {
public:
    void ResetToDefaults();
    void ResetToDefaultsFromTemplate(void* templateStruct, void* context);
};

// FUNCTION: 0x00795E20
void CreatureProperties::ResetToDefaultsFromTemplate(void* templateStruct, void* context)
{
    ResetToDefaults();
}
