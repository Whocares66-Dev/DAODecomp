#include "GraphicsStructures/Morph.h"
#include "Graphics/MaterialObject.h"
#include "Math/VectorUA4f.h"
#include "GUI/HeadPreset.h"

template <> ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(unsigned);
// Vector components accumulate by node name and then by material parameter name.
typedef ECBase::ECDynArray<Math::VectorUA4f> ParameterArray;
typedef StringMap<ParameterArray, ECBase::ECString> ParameterMap;
typedef StringMap<ParameterMap, ECBase::ECString> NodeParameters;
typedef GraphicsStructures::Morph::NodeMap::Map MorphNodes;

template <> MorphNodes::mapped_type &MorphNodes::operator[](const ECBase::ECString &);
template <>
__declspec(noalias) ParameterMap::Map::iterator ParameterMap::Map::_Mybase::lower_bound(const ECBase::ECString &);
template <>
__declspec(noalias) NodeParameters::Map::iterator NodeParameters::Map::_Mybase::lower_bound(const ECBase::ECString &);
template <> void std::vector<Math::VectorUA4f>::resize(unsigned, Math::VectorUA4f);
template <> __declspec(nothrow) void std::vector<Math::VectorUA4f>::_Tidy();
template <> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray()
{
}

template <class M>
static __forceinline const ECBase::ECString &ParameterName(const M &map, const typename M::Cursor &cursor)
{
    return cursor.second ? cursor.first->first : map.name;
}

template <class M>
static __forceinline typename M::Map::mapped_type *FindParameter(M &parameters, const ECBase::ECString &key)
{
    if (!parameters.map.empty())
    {
        typename M::Map::iterator it = parameters.map.find(key);
        if (it != parameters.map.end())
            return &it->second;
    }
    return &parameters.defaultValue;
}

// FUNCTION: 0x00570B30
void GraphicsStructures::Morph::ApplyMaterialParameters(const void *source)
{
    const GUI::HeadPreset *preset = static_cast<const GUI::HeadPreset *>(source);
    NodeParameters values(static_cast<const ParameterMap &>(ParameterMap(ParameterArray(0u))));

    for (unsigned i = 0; i < preset->values.size(); ++i)
    {
        const GUI::HeadPreset::MaterialValue &param = preset->values[i];
        NodeInfo &node = nodes.map[param.name];
        if (!node.material)
            node.material = new Graphics::MaterialObject(manager);
        if (param.component < 0)
        {
            node.material->SetFloatParameter(const_cast<ECBase::ECString *>(&param.value), param.weight);
        }
        else
        {
            if (!values.HasKey(param.name))
            {
                ParameterMap initial(ParameterArray(0u));
                values.Insert(param.name, initial);
            }
            if (!values.FindOrDefault(param.name)->HasKey(param.value))
            {
                ParameterArray initial(0u);
                values.FindOrDefault(param.name)->Insert(param.value, initial);
            }
            ParameterArray *array = values.FindOrDefault(param.name)->FindOrDefault(param.value);
            if (array->size() <= static_cast<unsigned>(param.component) / 4)
                array->resize(param.component / 4 + 1, Math::Float4::Zero());
            Math::VectorUA4f &vector = (*array)[param.component / 4];
            switch (param.component % 4)
            {
            case 0:
                vector.x = param.weight;
                break;
            case 1:
                vector.y = param.weight;
                break;
            case 2:
                vector.z = param.weight;
                break;
            case 3:
                vector.w = param.weight;
                break;
            }
        }
    }

    for (unsigned i = 0; i < preset->materials.size(); ++i)
    {
        const GUI::HeadPreset::MaterialVector &param = preset->materials[i];
        NodeInfo &node = nodes.map[param.material];
        if (!node.material)
            node.material = new Graphics::MaterialObject(manager);
        if (!values.HasKey(param.material))
        {
            ParameterMap initial(ParameterArray(0u));
            values.Insert(param.material, initial);
        }
        if (!FindParameter(values, param.material)->HasKey(param.parameter))
        {
            ParameterArray initial(0u);
            FindParameter(values, param.material)->Insert(param.parameter, initial);
        }
        ParameterArray *array = FindParameter(*FindParameter(values, param.material), param.parameter);
        if (array->size() <= static_cast<unsigned>(param.component))
            array->resize(param.component + 1, Math::Float4::Zero());
        Math::VectorUA4f &vector = (*array)[param.component];
        vector.Math::VectorUA4f::VectorUA4f(&param.vector);
    }

    NodeParameters::Cursor nodeCursor = values.First();
    while (nodeCursor.second)
    {
        NodeInfo &node = nodes.map[ParameterName(values, nodeCursor)];
        ParameterMap &inner = values.GetValue(nodeCursor);
        ParameterMap::Cursor parameterCursor = inner.First();
        while (parameterCursor.second)
        {
            ParameterArray &array = inner.GetValue(parameterCursor);
            if (array.size() == 1)
                node.material->SetVector4Parameter(
                    const_cast<ECBase::ECString *>(&ParameterName(inner, parameterCursor)),
                    reinterpret_cast<const Math::Float4 &>(array[0]));
            else
                node.material->SetVector4ArrayParameter(
                    const_cast<ECBase::ECString *>(&ParameterName(inner, parameterCursor)), &array);

            inner.Next(parameterCursor);
        }
        values.Next(nodeCursor);
    }

    for (unsigned i = 0; i < preset->textures.size(); ++i)
    {
        const GUI::HeadPreset::Texture &param = preset->textures[i];
        NodeInfo &node = nodes.map[param.part];
        if (!node.material)
            node.material = new Graphics::MaterialObject(manager);
        if (param.texture.empty())
        {
            static Multithreading::SynchSafePointer<Graphics::Texture> s_nullTexture(0);
            node.material->SetTextureParameter(&param.parameter, s_nullTexture);
        }
        else
            node.material->SetTextureParameterByName(const_cast<ECBase::ECString *>(&param.parameter),
                                                     const_cast<ECBase::ECString *>(&param.texture));
    }
}
