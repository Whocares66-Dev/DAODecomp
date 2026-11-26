#include "Graphics/MaterialObject.h"

// FUNCTION: 0x004FF470
void Graphics::MaterialObject::GetMemoryFootprint(int* size, int* video_size)
{
    *size = 0;
    *video_size = 0;
    *size += sizeof(MaterialObject);
    *size += name1C.size() * sizeof(wchar_t);
    *size += name54.size() * sizeof(wchar_t);

    {
        Map<unsigned int, Multithreading::SynchSafePointer<int> >::Iterator it;
        const Map<unsigned int, Multithreading::SynchSafePointer<int> >* texMap =
            reinterpret_cast<const Map<unsigned int, Multithreading::SynchSafePointer<int> >*>(&textureDefaults);
        texMap->Begin(it);
        while (it.valid) {
            *size += sizeof(unsigned int);
            texMap->Next(it);
        }
    }

    {
        Map<unsigned int, ECBase::ECDynArray<Math::Float4> >::Iterator it;
        vector4ArrayDefaults.Begin(it);
        while (it.valid) {
            *size += sizeof(unsigned int);
            *size += vector4ArrayDefaults.Value(it).size() * sizeof(Math::Float4);
            vector4ArrayDefaults.Next(it);
        }
    }

    {
        Map<unsigned int, float>::Iterator it;
        floatDefaults.Begin(it);
        while (it.valid) {
            *size += sizeof(unsigned int) + sizeof(float);
            floatDefaults.Next(it);
        }
    }

    {
        Map<unsigned int, void*>::Iterator it;
        matrixDefaults.Begin(it);
        while (it.valid) {
            *size += sizeof(unsigned int) + sizeof(void*);
            matrixDefaults.Next(it);
        }
    }

    *size += declaredTextures.capacity() * sizeof(MaterialTextureDeclaration);
}
