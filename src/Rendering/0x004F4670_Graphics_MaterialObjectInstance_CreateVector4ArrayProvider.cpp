#include <new>
#include <xmmintrin.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace ECBase {
    template<class T> struct ECDynArray {
        int pad[4];
    };
}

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
                value = *(const T*)src;
            }
            T value;
        };

        template<class T, class A> class ParameterValueProvider {
        public:
            ParameterValueProvider(void* src) : access(src) {}
            ParameterValueProvider(const T& v);
            virtual ~ParameterValueProvider() {}
            A access;
        };

        static void* __stdcall CreateVector4ArrayProvider(void* value, bool byReference);
    };
}

// FUNCTION: 0x004F4670
void* __stdcall Graphics::MaterialObjectInstance::CreateVector4ArrayProvider(void* value, bool byReference)
{
    if (byReference) {
        return new ParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>, ParameterAccessByReference<ECBase::ECDynArray<Math::VectorUA4f> > >(value);
    }
    return new ParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f>, ParameterAccessByValue<ECBase::ECDynArray<Math::VectorUA4f> > >(*(ECBase::ECDynArray<Math::VectorUA4f>*)value);
}
