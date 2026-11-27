#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"
#include "Math/VectorUA4f.h"
#include "Stub.h"

template<> void std::vector<Math::VectorUA4f>::resize(unsigned int n);

// FUNCTION: 0x004F4780
void Graphics::MaterialObjectInstance::SetVector4ArrayParameter(void* name, void* value, bool byReference)
{
    typedef ECBase::ECDynArray<Math::VectorUA4f> Vector4Array;
    MaterialParameterNames* names = MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Map<unsigned int, void*>::Tree& m = vector4ArrayProviders.entries;
    if (m.find(id) != m.end()) {
        static_cast<IParameterValueProvider<Vector4Array>*>(m[id])->Set((const Vector4Array*)value);
        return;
    }
    Vector4Array* val = static_cast<Vector4Array*>(value);
    IParameterValueProvider<Vector4Array>* provider =
        static_cast<IParameterValueProvider<Vector4Array>*>(CreateVector4ArrayProvider(val, byReference));
    Vector4Array* def = reinterpret_cast<Vector4Array*>(
        static_cast<Multithreading::SynchSafePointer<MaterialObject>*>(
            reinterpret_cast< ::Stub*>(this)->GetAddress_0x4())->Get()->FindVector4ArrayParameter(name));
    if (def != 0) {
        unsigned int defSize = def->InlineSize();
        unsigned int valSize = val->InlineSize();
        if (defSize > valSize && !byReference) {
            Vector4Array* dst = static_cast<Vector4Array*>(provider->Get());
            dst->resize(defSize);
            for (unsigned int i = valSize; i < defSize; ++i) {
                Math::VectorUA4f& srcElem = (*def)[i];
                Math::VectorUA4f& dstElem = (*dst)[i];
                (&dstElem)->Math::VectorUA4f::VectorUA4f((const void*)&srcElem);
            }
        }
    }
    m[id] = provider;
}
