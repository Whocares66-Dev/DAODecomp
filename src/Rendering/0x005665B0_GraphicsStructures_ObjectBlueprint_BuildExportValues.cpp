#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ExportValue.h"

__forceinline GraphicsStructures::ExportValue& GetExportValueAt(GraphicsStructures::Object* object, unsigned int idx)
{
    if (idx < object->exportValues.InlineSize())
        return object->exportValues.RawFirst()[idx];
    return GraphicsStructures::Object::s_nullExportValue;
}

// FUNCTION: 0x005665B0
void GraphicsStructures::ObjectBlueprint::BuildExportValues(Object* object)
{
    unsigned int count = exports.size();
    bool unused = false;
    for (unsigned int i = 0; i < count; ++i) {
        ModelExport& exp = exports[i];
        unsigned int exportCount = object->exportValues.size();
        if (exp.valueIndex < exportCount) {
            ExportValue* val = &GetExportValueAt(object, exp.valueIndex);
            switch (exp.controllerType) {
            case 0: {
                void* p = object->GetRemoteMaterialField(exp.variableType, &unused);
                if (p != 0) {
                    val->Init2(p, const_cast<wchar_t*>(exp.name.c_str()));
                    val->valueType = 1;
                }
                break;
            }
            case 2: {
                float* p = (float*)object->GetRemoteMaterialField(exp.variableType, &unused);
                if (p != 0) {
                    val->Init2(p, const_cast<wchar_t*>(exp.name.c_str()));
                    val->valueType = 2;
                }
                break;
            }
            case 3: {
                float* p = (float*)object->GetRemoteMaterialField(exp.variableType, &unused);
                if (p != 0) {
                    val->InitScalar2(p, const_cast<wchar_t*>(exp.name.c_str()));
                    val->valueType = 0;
                }
                break;
            }
            case 9: {
                int* p = (int*)object->GetRemoteMaterialField(exp.variableType, &unused);
                if (p != 0) {
                    val->Init(p, const_cast<wchar_t*>(exp.name.c_str()));
                    val->valueType = 3;
                }
                break;
            }
            }
        }
    }
}
