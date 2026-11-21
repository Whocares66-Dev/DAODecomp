#include <new>
#include <xmmintrin.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

namespace Graphics {
    class MaterialObjectInstance {
    public:
        template<class T> struct ParameterAccessByReference {
            ParameterAccessByReference(void* v) : value((T*)v) {}
            T* value;
        };

        template<class T> struct ParameterAccessByValue {
            ParameterAccessByValue(const void* src) {
                value.v[0] = ((const float*)src)[0];
            }
            ~ParameterAccessByValue();
            T value;
        };

        template<class T, class A> class ParameterValueProvider {
        public:
            ParameterValueProvider(void* src) : access(src) {}
            virtual ~ParameterValueProvider() {}
            A access;
        };

        static void* __stdcall CreateVector4Provider(void* value, bool byReference);
    };
}

template<> Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f, Graphics::MaterialObjectInstance::ParameterAccessByValue<Math::VectorUA4f> >::ParameterValueProvider(void* src);

// FUNCTION: 0x004F29B0
void* __stdcall Graphics::MaterialObjectInstance::CreateVector4Provider(void* value, bool byReference)
{
    if (byReference) {
        return new Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f, ParameterAccessByReference<Math::VectorUA4f> >(value);
    }
    return new Graphics::MaterialObjectInstance::ParameterValueProvider<Math::VectorUA4f, ParameterAccessByValue<Math::VectorUA4f> >(value);
}
