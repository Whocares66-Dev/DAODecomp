extern unsigned int g_scriptVarTemplateSVI1;
extern unsigned int g_scriptVarTemplateSVF1;
extern unsigned int g_scriptVarTemplateSVS1;
extern unsigned int g_scriptVarTemplateSVO1;
extern unsigned int g_scriptVarTemplateSVR1;

class ScriptVariableTable {
public:
    static unsigned int __stdcall GetSaveLabelForType(unsigned char variableType);
};

// FUNCTION: 0x007024A0
unsigned int __stdcall ScriptVariableTable::GetSaveLabelForType(unsigned char variableType)
{
    switch (variableType) {
    case 1:
        return g_scriptVarTemplateSVI1;
    case 2:
        return g_scriptVarTemplateSVF1;
    case 3:
        return g_scriptVarTemplateSVS1;
    case 4:
        return g_scriptVarTemplateSVO1;
    case 12:
        return g_scriptVarTemplateSVR1;
    default:
        return 0;
    }
}
