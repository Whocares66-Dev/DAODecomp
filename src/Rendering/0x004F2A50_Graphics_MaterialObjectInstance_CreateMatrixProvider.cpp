#include <new>
#include <xmmintrin.h>

namespace Math {
    struct __declspec(align(16)) Matrix4x4f {
        __m128 row[4];
    };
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
                value.row[0] = ((const __m128*)src)[0];
                value.row[1] = ((const __m128*)src)[1];
                value.row[2] = ((const __m128*)src)[2];
                value.row[3] = ((const __m128*)src)[3];
            }
            T value;
        };

        template<class T, class A> class ParameterValueProvider {
        public:
            ParameterValueProvider(void* src) : access(src) {}
            virtual ~ParameterValueProvider() {}
            A access;
        };

        static void* __stdcall CreateMatrixProvider(void* value, bool byReference);
    };
}

// FUNCTION: 0x004F2A50
void* __stdcall Graphics::MaterialObjectInstance::CreateMatrixProvider(void* value, bool byReference)
{
    if (byReference) {
        ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByReference<Math::Matrix4x4f> >* p =
            new (operator new(8)) ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByReference<Math::Matrix4x4f> >(value);
        return p;
    } else {
        ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByValue<Math::Matrix4x4f> >* p =
            new (operator new(0x50)) ParameterValueProvider<Math::Matrix4x4f, ParameterAccessByValue<Math::Matrix4x4f> >(value);
        return p;
    }
    return 0;
}
