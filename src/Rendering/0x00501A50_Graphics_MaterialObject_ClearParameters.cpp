#include "Graphics/MaterialObject.h"
#include "Math/Matrix4x4f.h"

// FUNCTION: 0x00501A50
void Graphics::MaterialObject::ClearParameters()
{
    {
        Map<unsigned int, void*>::Iterator it;
        matrixDefaults.Begin(it);
        if (it.valid) {
            do {
                delete (Math::Matrix4x4f*)matrixDefaults.Value(it);
                matrixDefaults.Next(it);
            } while (it.valid);
        }
    }
    {
        Map<unsigned int, Math::Float4>::Iterator it;
        vector4Defaults.Begin(it);
        if (it.valid) {
            do {
                vector4Defaults.Next(it);
            } while (it.valid);
        }
    }
    {
        Map<unsigned int, float>::Iterator it;
        floatDefaults.Begin(it);
        if (it.valid) {
            do {
                floatDefaults.Next(it);
            } while (it.valid);
        }
    }
    textureDefaults.clear();
    vector4ArrayDefaults.entries.clear();
    vector4Defaults.entries.clear();
    floatDefaults.entries.clear();
    soundTypeDefaults.entries.clear();
    matrixDefaults.entries.clear();
    declaredTextures.Clear(false);
}
