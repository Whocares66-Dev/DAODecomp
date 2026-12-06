// The original translation unit of the object 0x00891090..0x00895EB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Input.h"
#include "InputModeGroup.h"
#include "Input/DeviceStates.h"
#include "Input/StateAnswer.h"
#include <windows.h>
#include "InputModes.h"
#include "Eclipse/GroupedInputMappings.h"
#include "InputWord.h"
#include "InputMapper.h"
#include "CClientOptions.h"
#include "CRules.h"

extern Input *g_input;

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

// The executable calls this instantiation out of line.
template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &);

template __declspec(noinline) __declspec(noalias) std::pair<std::list<unsigned int>::iterator, bool>::pair();

template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) unsigned int *ECBase::ECList<unsigned int>::GetNext_0xC(Cursor *cursor);

static __forceinline unsigned int &CurrentBindingIndex(Input::BindingList *list,
                                                       const Input::BindingList::Cursor *__restrict cursor)
{
    if (cursor->second)
        return *cursor->first;
    return list->defaultValue;
}

#include "DisableKeyRemappingMessage.h"
#include "EclipseGame.h"
#include "EnableKeyRemappingMessage.h"
#include "IniFile.h"
#include "RawInputMessage.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "OnlineFeatures.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo Eclipse::GroupedInputMappings::s_classInfo = {-1, 0};

inline IniFile::~IniFile()
{
    Clear();
}

#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"

Eclipse::GroupedInputMappings *g_groupedInputMappings;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

#include <string.h>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Graphics/DeviceStatePair.h"
#include "TexManager/TexturePool.h"
#include "GFxMovieView.h"
#include "GuiMovieEntry.h"
#include "GraphicsStructures/ClothAttachment.h"
#include "SmartData/TokenPath.h"
#include "Gff4/ListReader.h"
#include "CCArea.h"
#include "MapTrail.h"
#include "EC/Cutscene/Actor.h"
#include "D3DDriver/ShaderMember.h"
#include "Math/Vector3.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/Material.h"
#include "EC/Cutscene/Actor/ActionFrameBufferEffect.h"
#include "Resource.h"

// The array members the units that call them declare out of line (body-less `template<>` declarations) and the exe
// emits as one COMDAT per element type. Explicit instantiations of the template's own bodies; where the exe's
// default element differs from what the compiler builds for T() the body is written out.

using namespace ECBase;

// FUNCTION: 0x00891090
InputBinding::InputBinding()
{
    firstKey = 0;
    secondKey = 0;
    hasFirstKey = 0;
    hasSecondKey = 0;
}

// FUNCTION: 0x008910A0
InputBinding::InputBinding(int key)
{
    firstKey = key;
    secondKey = 0;
    hasFirstKey = 1;
    hasSecondKey = 0;
}

// FUNCTION: 0x008910C0
InputBinding::InputBinding(int key1, int key2)
{
    firstKey = key1;
    secondKey = key2;
    hasFirstKey = 1;
    hasSecondKey = 1;
}

// FUNCTION: 0x008910E0
inline __declspec(noinline) int *InputBinding::FirstKey(int *out)
{
    *out = firstKey;
    return out;
}

// FUNCTION: 0x008910F0
inline __declspec(noinline) int *InputBinding::SecondKey(int *out)
{
    *out = secondKey;
    return out;
}

// FUNCTION: 0x00891100
int Input::IsKeyValidForBinding(int *index, unsigned int *word)
{
    unsigned int idx = *index;
    InputBinding *b;
    if (idx < bindings.InlineSize())
        b = &bindings.CheckedAt(idx);
    else
        b = (InputBinding *)&ECBase::ECDynArray<Input::Binding>::s_default;
    if (*word != 0)
    {
        // Validated's unused integer argument carries FirstKey's pointer in the
        // executable.
        if (InputWord::Validated(reinterpret_cast<InputWord *>(&word),
                                 reinterpret_cast<int>(b->FirstKey(reinterpret_cast<int *>(&index))),
                                 reinterpret_cast<InputWord *>(word))
                ->value == 0)
            return 0;
    }
    return 1;
}

// FUNCTION: 0x00891170
void Input::Bind(int *key, int input)
{
    unsigned idx = (unsigned)*key;
    Binding *p;
    if (idx < bindings.size())
        p = &bindings[idx];
    else
        p = &ECBase::ECDynArray<Binding>::s_default;
    unsigned int *value = reinterpret_cast<unsigned int *>(
        reinterpret_cast<InputWord *>(&key)->CopyDword(reinterpret_cast<const unsigned int *>(input)));
    *p = *(Binding *)&InputBinding(*value);
}

// FUNCTION: 0x008918E0 ECBase::ECDynArray<InputBinding>::ECDynArray
template ECBase::ECDynArray<InputBinding>::ECDynArray(unsigned int);

typedef ECBase::ECHashMap<int, Input::BindingList>::Base InputBindingMap;

typedef stdext::_Hmap_traits<int, Input::BindingList, InputBindingMap::key_compare, InputBindingMap::allocator_type,
                             false>
    InputBindingMapTraits;

// FUNCTION: 0x008919E0 stdext::_Hash<ListQueue>::_Hash
template __declspec(noinline) stdext::_Hash<InputBindingMapTraits>::_Hash(const InputBindingMap::key_compare &,
                                                                          const InputBindingMap::allocator_type &);

// FUNCTION: 0x00891B40
template <>
ECBase::ECHashMap<int, Input::BindingList>::ECHashMap(Input::BindingList value)
    : Base(Base::key_compare(), Base::allocator_type()), defaultKey(0), defaultValue(value)
{
}

// FUNCTION: 0x00891BC0
Input::Input() : bindings(0), map(BindingList(0))
{
}

// FUNCTION: 0x00891C30
Input *Input::Get()
{
    if (g_input == 0)
    {
        g_input = new Input();
    }
    return g_input;
}

// FUNCTION: 0x00892210
int Input::AppendBinding(const InputWord *key, const int *input)
{
    bindings.push_back((const Binding &)InputBinding(key->value));
    int count = bindings.InlineSize();
    key = (const InputWord *)(count + -1);
    map[*input].push_back(*(unsigned int *)&key);
    return bindings.InlineSize() + -1;
}

// FUNCTION: 0x008922A0
int Input::AppendBindingPair(const InputWord *key1, const InputWord *key2, const int *input)
{
    bindings.push_back((const Binding &)InputBinding(key1->value, key2->value));
    key2 = (const InputWord *)(bindings.InlineSize() - 1);
    map[*input].push_back(*(unsigned int *)&key2);
    return bindings.InlineSize() - 1;
}

// True when any binding of the input is down (a pair binding needs both keys);
// false when the input modes block it.
// FUNCTION: 0x00892340
bool Input::IsDown(int *key)
{
    if (!InputModes::Get()->AllowsInput((unsigned int *)key))
        return false;
    BindingList *list = &map[*key];
    BindingList::Cursor it;
    bool result = false;
    list->GetFirst(&it);
    while (it.second)
    {
        InputBinding *b = &bindings[CurrentBindingIndex(list, &it)];
        if (b->hasSecondKey)
        {
            StateAnswer a, c;
            int k1, k2;
            ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey(&k1), &a);
            ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->SecondKey(&k2), &c);
            result = result || (a.AsBool() && c.AsBool());
        }
        else
        {
            StateAnswer a;
            int k1, k2;
            if (*b->FirstKey(&k1))
            {
                ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey(&k2), &a);
                result = result || a.AsBool();
            }
        }
        list->GetNext_0xC(&it);
    }
    return result;
}

// FUNCTION: 0x008924F0
int Input::IntValue(int *param_1)
{
    int *key = param_1;
    if (!((InputModes *)InputModes::Get())->AllowsInput((unsigned int *)key))
        return 0;
    BindingList *lst = &map[*key];
    unsigned int idx = static_cast<volatile unsigned int &>(lst->front());
    InputBinding *b;
    b = (InputBinding *)&bindings[idx];
    int *p = b->FirstKey((int *)&param_1);
    if (*p == 0)
        return 0;
    StateAnswer ans;
    ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey((int *)&param_1), &ans);
    return ans.AsInt();
}

// FUNCTION: 0x008925B0
float Input::FloatValue(int *param_1)
{
    int *key = param_1;
    if (!((InputModes *)InputModes::Get())->AllowsInput((unsigned int *)key))
        return 0.0f;
    BindingList *lst = &map[*key];
    unsigned int idx = static_cast<volatile unsigned int &>(lst->front());
    InputBinding *b;
    b = (InputBinding *)&bindings[idx];
    int *p = b->FirstKey((int *)&param_1);
    if (*p == 0)
        return 0.0f;
    StateAnswer ans;
    ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned int *)b->FirstKey((int *)&param_1), &ans);
    return ans.AsFloat();
}

// FUNCTION: 0x00892670
int *Input::AxisPair(int *out, int *key)
{
    int *k = key;
    if (((InputModes *)InputModes::Get())->AllowsInput((unsigned int *)k))
    {
        BindingList *lst = &map[*k];
        unsigned int idx = static_cast<volatile unsigned int &>(lst->front());
        InputBinding *b;
        b = (InputBinding *)&bindings[idx];
        if (*b->FirstKey((int *)&key) != 0)
        {
            if (*b->SecondKey((int *)&key) != 0)
            {
                StateAnswer a;
                StateAnswer c;
                ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->FirstKey((int *)&key), &a);
                ((DeviceStates *)DeviceStates::Get())->GetInputState((unsigned *)b->SecondKey((int *)&key), &c);
                int hi = c.AsInt();
                out[0] = a.AsInt();
                out[1] = hi;
                return out;
            }
        }
    }
    out[1] = 0;
    out[0] = 0;
    return out;
}

// FUNCTION: 0x00892790
// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass 0x00895310.
inline __declspec(noinline) Messages::ClassInfo *Eclipse::GroupedInputMappings::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

// FUNCTION: 0x008927F0
ECBase::ECString Eclipse::GroupedInputMappings::GroupedInputs::GetName()
{
    return name;
}

// FUNCTION: 0x00892820
void Eclipse::GroupedInputMappings::AddMapperEntry(const unsigned int &key, const unsigned int &state,
                                                   const ECBase::ECString &text, const bool &flag)
{
    InputMapper::Get()->AddEntry(const_cast<unsigned int *>(&key), const_cast<unsigned int *>(&state),
                                 const_cast<ECBase::ECString *>(&text), const_cast<bool *>(&flag));
}

// FUNCTION: 0x00892850
void Eclipse::GroupedInputMappings::BindWithModifierVariants(const InputWord &keyRef, const int &inputRef,
                                                             bool withModifiers)
{
    InputWord *key = const_cast<InputWord *>(&keyRef);
    int *input = const_cast<int *>(&inputRef);
    // Keep the compiler-assigned slots for the modifier temporaries.
    struct
    {
        unsigned int local_100;
        InputWord local_fc;
        unsigned int local_f8[4];
        InputWord local_e8;
        InputWord local_e4;
        unsigned int local_e0[4];
        InputWord local_d0;
        InputWord local_cc;
        unsigned int local_c8[4];
        InputWord local_b8;
        InputWord local_b4;
        unsigned int local_b0[4];
        InputWord local_a0;
        InputWord local_9c;
        unsigned int local_98[4];
        InputWord local_88;
        InputWord local_84;
        unsigned int local_80[3];
        InputWord local_74;
        InputWord local_70;
        unsigned int local_6c[4];
        InputWord local_5c;
        unsigned int local_58;
        unsigned int local_54[3];
        InputWord local_48;
        InputWord local_44;
        InputWord local_40;
        InputWord local_3c;
        InputWord local_38;
        InputWord local_34;
        InputWord local_30;
        InputWord local_2c;
        InputWord local_28;
        InputWord local_24;
        InputWord local_20;
        InputWord local_1c;
        InputWord local_18;
        InputWord local_14;
        InputWord local_10;
        InputWord local_c;
        InputWord local_8;
        InputWord local_4;
    } locals;
    unsigned int deviceBits;
    unsigned int *word;

    if (withModifiers != '\0')
    {
        deviceBits = key->value & 0xf0000000;
        if ((int)deviceBits <= 0x30000000)
        {
            if (deviceBits == 0x30000000)
                goto LAB_common;
            if (deviceBits != 0x10000000)
            {
                if (deviceBits != 0x20000000)
                    return;
                locals.local_80[0] = 0;
                locals.local_f8[0] = key->GetCode();
                word = locals.local_40.MakeMouse(locals.local_f8, locals.local_80);
                locals.local_44.CopyDword(word);
                Input::Get()->AppendBinding(&locals.local_44, input);
                locals.local_f8[2] = 0x100000;
                locals.local_80[2] = key->GetCode();
                word = locals.local_38.MakeMouse(locals.local_80 + 2, locals.local_f8 + 2);
                locals.local_e8.CopyDword(word);
                Input::Get()->AppendBinding(&locals.local_e8, input);
                locals.local_54[1] = 0x400000;
                locals.local_e0[0] = key->GetCode();
                word = locals.local_10.MakeMouse(locals.local_e0, locals.local_54 + 1);
                locals.local_70.CopyDword(word);
                Input::Get()->AppendBinding(&locals.local_70, input);
                locals.local_e0[2] = 0x200000;
                locals.local_58 = key->GetCode();
                word = locals.local_30.MakeMouse(&locals.local_58, locals.local_e0 + 2);
                locals.local_d0.CopyDword(word);
                Input::Get()->AppendBinding(&locals.local_d0, input);
                locals.local_6c[1] = 0x500000;
                locals.local_c8[0] = key->GetCode();
                word = locals.local_18.MakeMouse(locals.local_c8, locals.local_6c + 1);
                locals.local_48.CopyDword(word);
                Input::Get()->AppendBinding(&locals.local_48, input);
                locals.local_c8[2] = 0x600000;
                locals.local_6c[3] = key->GetCode();
                word = locals.local_28.MakeMouse(locals.local_6c + 3, locals.local_c8 + 2);
                locals.local_b8.CopyDword(word);
                Input::Get()->AppendBinding(&locals.local_b8, input);
                locals.local_80[1] = 0x300000;
                locals.local_b0[0] = key->GetCode();
                word = locals.local_8.MakeMouse(locals.local_b0, locals.local_80 + 1);
                locals.local_74.CopyDword(word);
                Input::Get()->AppendBinding(&locals.local_74, input);
                locals.local_b0[2] = 0x700000;
                locals.local_6c[0] = key->GetCode();
                word = locals.local_20.MakeMouse(locals.local_6c, locals.local_b0 + 2);
                locals.local_a0.CopyDword(word);
                Input::Get()->AppendBinding(&locals.local_a0, input);
                return;
            }
            locals.local_6c[2] = 0;
            locals.local_98[0] = key->GetCode();
            word = locals.local_3c.MakeKeyboard(locals.local_98, locals.local_6c + 2);
            locals.local_5c.CopyDword(word);
            Input::Get()->AppendBinding(&locals.local_5c, input);
            locals.local_98[2] = 0x100000;
            locals.local_54[0] = key->GetCode();
            word = locals.local_34.MakeKeyboard(locals.local_54, locals.local_98 + 2);
            locals.local_88.CopyDword(word);
            Input::Get()->AppendBinding(&locals.local_88, input);
            locals.local_54[2] = 0x400000;
            locals.local_100 = key->GetCode();
            word = locals.local_2c.MakeKeyboard(&locals.local_100, locals.local_54 + 2);
            locals.local_fc.CopyDword(word);
            Input::Get()->AppendBinding(&locals.local_fc, input);
            locals.local_f8[1] = 0x200000;
            locals.local_f8[3] = key->GetCode();
            word = locals.local_24.MakeKeyboard(locals.local_f8 + 3, locals.local_f8 + 1);
            locals.local_e4.CopyDword(word);
            Input::Get()->AppendBinding(&locals.local_e4, input);
            locals.local_e0[1] = 0x500000;
            locals.local_e0[3] = key->GetCode();
            word = locals.local_1c.MakeKeyboard(locals.local_e0 + 3, locals.local_e0 + 1);
            locals.local_cc.CopyDword(word);
            Input::Get()->AppendBinding(&locals.local_cc, input);
            locals.local_c8[1] = 0x600000;
            locals.local_c8[3] = key->GetCode();
            word = locals.local_14.MakeKeyboard(locals.local_c8 + 3, locals.local_c8 + 1);
            locals.local_b4.CopyDword(word);
            Input::Get()->AppendBinding(&locals.local_b4, input);
            locals.local_b0[1] = 0x300000;
            locals.local_b0[3] = key->GetCode();
            word = locals.local_c.MakeKeyboard(locals.local_b0 + 3, locals.local_b0 + 1);
            locals.local_9c.CopyDword(word);
            Input::Get()->AppendBinding(&locals.local_9c, input);
            locals.local_98[1] = 0x700000;
            locals.local_98[3] = key->GetCode();
            word = locals.local_4.MakeKeyboard(locals.local_98 + 3, locals.local_98 + 1);
            locals.local_84.CopyDword(word);
            Input::Get()->AppendBinding(&locals.local_84, input);
            return;
        }
        if (deviceBits != 0x40000000)
            return;
    LAB_common:
        Input::Get()->AppendBinding(key, input);
        return;
    }
    Input::Get()->AppendBinding(key, input);
}

// FUNCTION: 0x00892DC0
void Eclipse::GroupedInputMappings::BindPairWithModifierVariants(const InputWord &firstKeyRef,
                                                                 const InputWord &secondKeyRef, const int &inputRef,
                                                                 bool withModifiers)
{
    InputWord *firstKey = const_cast<InputWord *>(&firstKeyRef);
    InputWord *secondKey = const_cast<InputWord *>(&secondKeyRef);
    int *input = const_cast<int *>(&inputRef);
    // Keep the compiler-assigned slots for the modifier temporaries.
    struct
    {
        unsigned int local_200;
        InputWord local_1fc;
        unsigned int local_1f8;
        InputWord local_1f4;
        unsigned int local_1f0[2];
        InputWord local_1e8;
        unsigned int local_1e4;
        unsigned int local_1e0[3];
        unsigned int local_1d4;
        InputWord local_1d0;
        InputWord local_1cc;
        unsigned int local_1c8;
        InputWord local_1c4;
        unsigned int local_1c0[2];
        InputWord local_1b8;
        unsigned int local_1b4;
        unsigned int local_1b0[3];
        unsigned int local_1a4;
        InputWord local_1a0;
        InputWord local_19c;
        unsigned int local_198;
        InputWord local_194;
        unsigned int local_190[2];
        InputWord local_188;
        unsigned int local_184;
        unsigned int local_180[3];
        unsigned int local_174;
        InputWord local_170;
        InputWord local_16c;
        unsigned int local_168;
        InputWord local_164;
        unsigned int local_160[2];
        InputWord local_158;
        unsigned int local_154;
        unsigned int local_150[3];
        unsigned int local_144;
        InputWord local_140;
        InputWord local_13c;
        unsigned int local_138;
        InputWord local_134;
        unsigned int local_130[2];
        InputWord local_128;
        unsigned int local_124;
        unsigned int local_120[3];
        unsigned int local_114;
        InputWord local_110;
        InputWord local_10c;
        unsigned int local_108;
        InputWord local_104;
        unsigned int local_100;
        InputWord local_fc;
        InputWord local_f8;
        unsigned int local_f4[4];
        InputWord local_e4;
        InputWord local_e0;
        unsigned int local_dc[4];
        InputWord local_cc;
        InputWord local_c8;
        unsigned int local_c4[3];
        InputWord local_b8;
        InputWord local_b4;
        unsigned int local_b0[5];
        InputWord local_9c;
        InputWord local_98;
        unsigned int local_94[5];
        InputWord local_80;
        InputWord local_7c;
        InputWord local_78;
        InputWord local_74;
        InputWord local_70;
        InputWord local_6c;
        InputWord local_68;
        InputWord local_64;
        InputWord local_60;
        InputWord local_5c;
        InputWord local_58;
        InputWord local_54;
        InputWord local_50;
        InputWord local_4c;
        InputWord local_48;
        InputWord local_44;
        InputWord local_40;
        InputWord local_3c;
        InputWord local_38;
        InputWord local_34;
        InputWord local_30;
        InputWord local_2c;
        InputWord local_28;
        InputWord local_24;
        InputWord local_20;
        InputWord local_1c;
        InputWord local_18;
        InputWord local_14;
        InputWord local_10;
        InputWord local_c;
        InputWord local_8;
        InputWord local_4;
    } locals;
    unsigned int deviceBits;
    unsigned int *word;
    if (withModifiers != 0)
    {
        deviceBits = firstKey->value & 0xf0000000;
        if ((int)deviceBits <= 0x30000000)
        {
            if (deviceBits == 0x30000000)
                goto common;
            if (deviceBits != 0x10000000)
            {
                if (deviceBits != 0x20000000)
                    return;
                locals.local_100 = 0;
                locals.local_1f8 = secondKey->GetCode();
                word = locals.local_80.MakeMouse(&locals.local_1f8, &locals.local_100);
                locals.local_f8.CopyDword(word);
                locals.local_94[4] = 0;
                locals.local_1f0[0] = firstKey->GetCode();
                word = locals.local_78.MakeMouse(locals.local_1f0, locals.local_94 + 4);
                locals.local_1e8.CopyDword(word);
                Input::Get()->AppendBindingPair(&locals.local_1e8, &locals.local_f8, input);

                locals.local_b0[4] = 0x100000;
                locals.local_1e0[0] = secondKey->GetCode();
                word = locals.local_20.MakeMouse(locals.local_1e0, locals.local_b0 + 4);
                locals.local_b8.CopyDword(word);
                locals.local_f4[1] = 0x100000;
                locals.local_1e0[2] = firstKey->GetCode();
                word = locals.local_70.MakeMouse(locals.local_1e0 + 2, locals.local_f4 + 1);
                locals.local_1d0.CopyDword(word);
                Input::Get()->AppendBindingPair(&locals.local_1d0, &locals.local_b8, input);

                locals.local_f4[3] = 0x400000;
                locals.local_1c8 = secondKey->GetCode();
                word = locals.local_38.MakeMouse(&locals.local_1c8, locals.local_f4 + 3);
                locals.local_e0.CopyDword(word);
                locals.local_94[1] = 0x400000;
                locals.local_1c0[0] = firstKey->GetCode();
                word = locals.local_68.MakeMouse(locals.local_1c0, locals.local_94 + 1);
                locals.local_1b8.CopyDword(word);
                Input::Get()->AppendBindingPair(&locals.local_1b8, &locals.local_e0, input);

                locals.local_b0[0] = 0x200000;
                locals.local_1b0[0] = secondKey->GetCode();
                word = locals.local_10.MakeMouse(locals.local_1b0, locals.local_b0);
                locals.local_98.CopyDword(word);
                locals.local_dc[1] = 0x200000;
                locals.local_1b0[2] = firstKey->GetCode();
                word = locals.local_60.MakeMouse(locals.local_1b0 + 2, locals.local_dc + 1);
                locals.local_1a0.CopyDword(word);
                Input::Get()->AppendBindingPair(&locals.local_1a0, &locals.local_98, input);

                locals.local_dc[3] = 0x500000;
                locals.local_198 = secondKey->GetCode();
                word = locals.local_30.MakeMouse(&locals.local_198, locals.local_dc + 3);
                locals.local_c8.CopyDword(word);
                locals.local_b0[2] = 0x500000;
                locals.local_190[0] = firstKey->GetCode();
                word = locals.local_58.MakeMouse(locals.local_190, locals.local_b0 + 2);
                locals.local_188.CopyDword(word);
                Input::Get()->AppendBindingPair(&locals.local_188, &locals.local_c8, input);

                locals.local_94[3] = 0x600000;
                locals.local_180[0] = secondKey->GetCode();
                word = locals.local_18.MakeMouse(locals.local_180, locals.local_94 + 3);
                locals.local_fc.CopyDword(word);
                locals.local_c4[1] = 0x600000;
                locals.local_180[2] = firstKey->GetCode();
                word = locals.local_50.MakeMouse(locals.local_180 + 2, locals.local_c4 + 1);
                locals.local_170.CopyDword(word);
                Input::Get()->AppendBindingPair(&locals.local_170, &locals.local_fc, input);

                locals.local_f4[0] = 0x300000;
                locals.local_168 = secondKey->GetCode();
                word = locals.local_28.MakeMouse(&locals.local_168, locals.local_f4);
                locals.local_e4.CopyDword(word);
                locals.local_f4[2] = 0x300000;
                locals.local_160[0] = firstKey->GetCode();
                word = locals.local_48.MakeMouse(locals.local_160, locals.local_f4 + 2);
                locals.local_158.CopyDword(word);
                Input::Get()->AppendBindingPair(&locals.local_158, &locals.local_e4, input);

                locals.local_dc[0] = 0x700000;
                locals.local_150[0] = secondKey->GetCode();
                word = locals.local_8.MakeMouse(locals.local_150, locals.local_dc);
                locals.local_cc.CopyDword(word);
                locals.local_dc[2] = 0x700000;
                locals.local_150[2] = firstKey->GetCode();
                word = locals.local_40.MakeMouse(locals.local_150 + 2, locals.local_dc + 2);
                locals.local_140.CopyDword(word);

                Input::Get()->AppendBindingPair(&locals.local_140, &locals.local_cc, input);
                return;
            }
            locals.local_c4[0] = 0;
            locals.local_138 = secondKey->GetCode();
            word = locals.local_7c.MakeKeyboard(&locals.local_138, locals.local_c4);
            locals.local_b4.CopyDword(word);
            locals.local_c4[2] = 0;
            locals.local_130[0] = firstKey->GetCode();
            word = locals.local_74.MakeKeyboard(locals.local_130, locals.local_c4 + 2);
            locals.local_128.CopyDword(word);
            Input::Get()->AppendBindingPair(&locals.local_128, &locals.local_b4, input);

            locals.local_b0[1] = 0x100000;
            locals.local_120[0] = secondKey->GetCode();
            word = locals.local_6c.MakeKeyboard(locals.local_120, locals.local_b0 + 1);
            locals.local_9c.CopyDword(word);
            locals.local_b0[3] = 0x100000;
            locals.local_120[2] = firstKey->GetCode();
            word = locals.local_64.MakeKeyboard(locals.local_120 + 2, locals.local_b0 + 3);
            locals.local_110.CopyDword(word);
            Input::Get()->AppendBindingPair(&locals.local_110, &locals.local_9c, input);

            locals.local_94[0] = 0x400000;
            locals.local_108 = secondKey->GetCode();
            word = locals.local_5c.MakeKeyboard(&locals.local_108, locals.local_94);
            locals.local_1fc.CopyDword(word);
            locals.local_94[2] = 0x400000;
            locals.local_200 = firstKey->GetCode();
            word = locals.local_54.MakeKeyboard(&locals.local_200, locals.local_94 + 2);
            locals.local_1f4.CopyDword(word);
            Input::Get()->AppendBindingPair(&locals.local_1f4, &locals.local_1fc, input);

            locals.local_1f0[1] = 0x200000;
            locals.local_1e4 = secondKey->GetCode();
            word = locals.local_4c.MakeKeyboard(&locals.local_1e4, locals.local_1f0 + 1);
            locals.local_1cc.CopyDword(word);
            locals.local_1e0[1] = 0x200000;
            locals.local_1d4 = firstKey->GetCode();
            word = locals.local_44.MakeKeyboard(&locals.local_1d4, locals.local_1e0 + 1);
            locals.local_1c4.CopyDword(word);
            Input::Get()->AppendBindingPair(&locals.local_1c4, &locals.local_1cc, input);

            locals.local_1c0[1] = 0x500000;
            locals.local_1b4 = secondKey->GetCode();
            word = locals.local_3c.MakeKeyboard(&locals.local_1b4, locals.local_1c0 + 1);
            locals.local_19c.CopyDword(word);
            locals.local_1b0[1] = 0x500000;
            locals.local_1a4 = firstKey->GetCode();
            word = locals.local_34.MakeKeyboard(&locals.local_1a4, locals.local_1b0 + 1);
            locals.local_194.CopyDword(word);
            Input::Get()->AppendBindingPair(&locals.local_194, &locals.local_19c, input);

            locals.local_190[1] = 0x600000;
            locals.local_184 = secondKey->GetCode();
            word = locals.local_2c.MakeKeyboard(&locals.local_184, locals.local_190 + 1);
            locals.local_16c.CopyDword(word);
            locals.local_180[1] = 0x600000;
            locals.local_174 = firstKey->GetCode();
            word = locals.local_24.MakeKeyboard(&locals.local_174, locals.local_180 + 1);
            locals.local_164.CopyDword(word);
            Input::Get()->AppendBindingPair(&locals.local_164, &locals.local_16c, input);

            locals.local_160[1] = 0x300000;
            locals.local_154 = secondKey->GetCode();
            word = locals.local_1c.MakeKeyboard(&locals.local_154, locals.local_160 + 1);
            locals.local_13c.CopyDword(word);
            locals.local_150[1] = 0x300000;
            locals.local_144 = firstKey->GetCode();
            word = locals.local_14.MakeKeyboard(&locals.local_144, locals.local_150 + 1);
            locals.local_134.CopyDword(word);
            Input::Get()->AppendBindingPair(&locals.local_134, &locals.local_13c, input);

            locals.local_130[1] = 0x700000;
            locals.local_124 = secondKey->GetCode();
            word = locals.local_c.MakeKeyboard(&locals.local_124, locals.local_130 + 1);
            locals.local_10c.CopyDword(word);
            locals.local_120[1] = 0x700000;
            locals.local_114 = firstKey->GetCode();
            word = locals.local_4.MakeKeyboard(&locals.local_114, locals.local_120 + 1);
            locals.local_104.CopyDword(word);

            Input::Get()->AppendBindingPair(&locals.local_104, &locals.local_10c, input);
            return;
        }
        if (deviceBits != 0x40000000)
            return;
    common:
        Input::Get()->AppendBindingPair(firstKey, secondKey, input);
        return;
    }
    Input::Get()->AppendBindingPair(firstKey, secondKey, input);
}

// FUNCTION: 0x008937D0
void Eclipse::GroupedInputMappings::AddBinding(const InputWord &key, const int &input)
{
    Input::Get()->AppendBinding(&key, &input);
}

// FUNCTION: 0x008937F0
void Eclipse::GroupedInputMappings::AddBindingPair(const InputWord &key1, const InputWord &key2, const int &input)
{
    Input::Get()->AppendBindingPair(&key1, &key2, &input);
}

// Folded ICF bodies for unsigned int list/queue operations (0x004DF670, 0x0071C190, 0x007D7B80).
template <> inline __declspec(noinline) unsigned int *ECBase::ECList<unsigned int>::GetFirst(Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

template <> inline __declspec(noinline) unsigned int *ECBase::ECList<unsigned int>::GetNext_0xC(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

// FUNCTION: 0x00893810
int *Eclipse::GroupedInputMappings::GroupedInputs::GetKeyWord(int *out, int slot)
{
    if (slot == 0)
    {
        *out = keyWord0;
        return out;
    }
    *out = keyWord1;
    return out;
}

// FUNCTION: 0x00893840
bool Eclipse::GroupedInputMappings::GroupedInputs::IsKeyValid(unsigned int *key)
{
    bool ok = !anyMappingValid;
    unsigned int i = 0;
    for (; i < firstKeyMappings.size(); i++)
    {
        unsigned char r;
        if ((*firstKeyMappings.GetOrDefault(i)).isMapper)
        {
            r = InputMapper::Get()->IsKeyValidForEntry((*firstKeyMappings.GetOrDefault(i)).mappingIndex, key);
        }
        else
        {
            r = Input::Get()->IsKeyValidForBinding(&(*firstKeyMappings.GetOrDefault(i)).inputIndex, key);
        }
        if (anyMappingValid)
        {
            ok = ok || r;
        }
        else
        {
            ok = ok && r;
        }
    }
    i = 0;
    for (; i < secondKeyMappings.size(); i++)
    {
        unsigned char r;
        if ((*secondKeyMappings.GetOrDefault(i)).isMapper)
        {
            r = InputMapper::Get()->IsKeyValidForEntry((*secondKeyMappings.GetOrDefault(i)).mappingIndex, key);
        }
        else
        {
            r = Input::Get()->IsKeyValidForBinding(&(*secondKeyMappings.GetOrDefault(i)).inputIndex, key);
        }
        if (anyMappingValid)
        {
            ok = ok || r;
        }
        else
        {
            ok = ok && r;
        }
    }
    return ok;
}

// FUNCTION: 0x00893A40
void Eclipse::GroupedInputMappings::GroupedInputs::SetKey(const InputWord &word, int slot)
{
    keysToSave |= 1u << slot;
    ECBase::ECDynArray<Mapping> *mappings = &firstKeyMappings;
    StringAttr *attr = &primaryMappedKey;
    unsigned int *keyWord = &keyWord0;

    if (slot == 1)
    {
        mappings = &secondKeyMappings;
        attr = &secondaryMappedKey;
        keyWord = &keyWord1;
    }

    for (unsigned int i = 0; i < mappings->size(); ++i)
    {
        if ((*mappings)[i].isMapper)
        {
            InputMapper::Get()->SetMappingValue((*mappings)[i].mappingIndex, &word);
        }
        else
        {
            Input::Get()->Bind(&(*mappings)[i].inputIndex, reinterpret_cast<int>(&word));
        }
    }

    *keyWord = word.value;
    attr->Set(word.ToDisplayText());
}

// FUNCTION: 0x00893BA0
ECBase::ECString Eclipse::GroupedInputMappings::TakeKey(int *key)
{
    ECBase::ECString result(L"");
    if (*key == 0)
        return result;
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        unsigned int slot = 0;
        do
        {
            int word;
            if (*(*actions.GetOrDefault(i))->GetKeyWord(&word, slot) == *key)
            {
                InputWord none;
                none.value = 0;
                (*actions.GetOrDefault(i))->SetKey(none, slot);
                result = (*actions.GetOrDefault(i))->GetName();
            }
            ++slot;
        } while (slot <= 1);
    }
    attrMap.NotifyObservers();
    return result;
}

// FUNCTION: 0x00893D70
void Eclipse::GroupedInputMappings::ClearKeys()
{
    unsigned int i = 0;
    while (i < actions.size())
    {
        InputWord none;
        none.value = 0;
        (*actions.GetOrDefault(i))->SetKey(none, 0);
        none.value = 0;
        (*actions.GetOrDefault(i))->SetKey(none, 1);
        ++i;
    }
    attrMap.NotifyObservers();
}

// The member names reach GetMemberId as const references, each a temporary
// built from its literal.
static __forceinline void RemoveNamedMember(SmartData::IAttribute *attr, const ECBase::ECString &name)
{
    attr->RemoveMember(attr->GetMemberId((void *)&name));
}

// FUNCTION: 0x00893E80
Eclipse::GroupedInputMappings::GroupedInputs::~GroupedInputs()
{
    SmartData::IAttribute *attr = this;
    RemoveNamedMember(attr, L"Description");
    RemoveNamedMember(attr, L"PrimaryMappedKey");
    RemoveNamedMember(attr, L"SecondaryMappedKey");
    RemoveNamedMember(attr, L"RemappingPrimary");
    RemoveNamedMember(attr, L"RemappingSecondary");
}

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<D3DDriver::ShaderMember> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

template ECDynArray<D3DDriver::ShaderMember>::ECDynArray(unsigned int);

namespace ECBase
{
// FUNCTION: 0x008940D0 ECBase::ECDynArray<Eclipse::GroupedInputMappings::Mapping>::ECDynArray
// the default element is left as the stack has it

template <>
__forceinline void ECDynArrayResizeDefault(std::vector<Eclipse::GroupedInputMappings::Mapping> &v, unsigned int n)
{
    Eclipse::GroupedInputMappings::Mapping element;
    v.resize(n, element);
}
} // namespace ECBase

// From src/Input/0x00894140_Eclipse_GroupedInputMappings_GroupedInputs_GroupedInputs.cpp
// The member names reach the table as temporaries built from their literals.
static __forceinline void RegisterNamedMember(SmartData::IAttribute *owner, void *member, ECBase::ECString name)
{
    const unsigned int crc = Crc32Wide(const_cast<wchar_t *>(name.c_str()), name.size());
    owner->AddMember(crc, member);
    owner->SetMemberName(&name, crc);
}

// FUNCTION: 0x00894140
Eclipse::GroupedInputMappings::GroupedInputs::GroupedInputs(const ECBase::ECString &p, LocString *text, bool valid,
                                                            bool hidden)
    : remappingPrimary(false), remappingSecondary(false), description(*text->GetText()),
      primaryMappedKey(ECBase::ECString()), secondaryMappedKey(ECBase::ECString()), firstKeyMappings(0),
      secondKeyMappings(0),
      anyMappingValid((memset(&keyWord0, 0, sizeof(keyWord0)), memset(&keyWord1, 0, sizeof(keyWord1)), valid)),
      hiddenFromIni(hidden), name(p), keysToSave(0)
{
    description.Set(*text->GetText());
    RegisterNamedMember(this, &description, L"Description");
    RegisterNamedMember(this, &primaryMappedKey, L"PrimaryMappedKey");
    RegisterNamedMember(this, &secondaryMappedKey, L"SecondaryMappedKey");
    RegisterNamedMember(this, &remappingPrimary, L"RemappingPrimary");
    RegisterNamedMember(this, &remappingSecondary, L"RemappingSecondary");
}

// FUNCTION: 0x00894490
void Eclipse::GroupedInputMappings::GroupedInputs::AddMapperEntries(const unsigned int *first,
                                                                    const unsigned int *second)
{
    Mapping m;
    m.mappingIndex = *first;
    m.isMapper = true;
    firstKeyMappings.push_back(m);
    m.mappingIndex = *second;
    m.isMapper = true;
    secondKeyMappings.push_back(m);
}

// FUNCTION: 0x008944E0
void Eclipse::GroupedInputMappings::GroupedInputs::AddInputBindingEntries(int *index0, int *index1)
{
    Mapping m;
    m.inputIndex = *index0;
    m.isMapper = false;
    firstKeyMappings.push_back(m);
    m.inputIndex = *index1;
    m.isMapper = false;
    secondKeyMappings.push_back(m);
}

// From src/Input/0x00894530_Eclipse_GroupedInputMappings_AddAction.cpp

// FUNCTION: 0x00894530
void Eclipse::GroupedInputMappings::AddAction(const ECBase::ECString &key, const LocString &desc, bool valid,
                                              bool hidden)
{
    SmartData::IAttribute &members = attrMap;
    ECBase::ECString *name = const_cast<ECBase::ECString *>(&key);
    if (!static_cast<unsigned char>(members.HasMember(members.GetMemberId(name))))
    {
        actions.Add(new GroupedInputs(key, const_cast<LocString *>(&desc), valid, hidden));
        SmartData::IAttribute *member = static_cast<SmartData::IAttribute *>(actions.Back());
        unsigned int crc = Crc32Wide(name->c_str(), name->size());
        members.AddMember(crc, member);
        members.SetMemberName(name, crc);
    }
}

// The lookup by id goes through the slot-0 vcall thunk (a pointer to the
// member), not the attribute's own call.
static __forceinline void *FindMemberOf(SmartData::IAttribute *attr, unsigned int id)
{
    return attr->CallVirtualSlot0(id);
}

// FUNCTION: 0x00894630
Eclipse::GroupedInputMappings::GroupedInputs *Eclipse::GroupedInputMappings::GetAction(ECBase::ECString key)
{
    SmartData::IAttribute *attribute = &attrMap;
    if (!static_cast<unsigned char>(attribute->HasMember(attribute->GetMemberId(&key))))
    {
        AddAction(key, LocString(L"<<ERROR: Uninitialized Mapping Label>>"), false, false);
    }
    void *member = FindMemberOf(attribute, attribute->GetMemberId(&key));
    return dynamic_cast<GroupedInputs *>(static_cast<SmartData::IAttribute *>(member));
}

// FUNCTION: 0x00894710
void *Eclipse::GroupedInputMappings::GetKeyText(const ECBase::ECString &name)
{
    GroupedInputs *g = GetAction(name);
    ECBase::ECString *p = g->primaryMappedKey.GetValueAddress();
    if (p->empty())
    {
        p = g->secondaryMappedKey.GetValueAddress();
        if (p->empty())
        {
            static ECBase::ECString s_noKeyMappedText(*LocString(0x61727).GetText());
            p = &s_noKeyMappedText;
        }
    }
    return p;
}

// FUNCTION: 0x008947F0
bool Eclipse::GroupedInputMappings::HandleMessage_EnableKeyRemappingMessage(void *msg)
{
    const EnableKeyRemappingMessage *m = static_cast<const EnableKeyRemappingMessage *>(msg);
    InputMapper::Get()->remapping = 1;
    name =
        reinterpret_cast<const ECBase::ECString &>(m->name); // the message header spells its +0x4 string std::wstring
    if (m->bindingSlot == 0)
    {
        GetAction(name)->remappingPrimary.Set(true);
        return true;
    }
    if (m->bindingSlot == 1)
    {
        GetAction(name)->remappingSecondary.Set(true);
        return true;
    }
    return true;
}

// FUNCTION: 0x00894880
bool Eclipse::GroupedInputMappings::HandleMessage_DisableKeyRemappingMessage(void *msg)
{
    GetAction(name)->remappingPrimary.Set(false);
    GetAction(name)->remappingSecondary.Set(false);
    InputMapper::Get()->remapping = 0;
    name.Assign(L"");
    return true;
}

typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, EnableKeyRemappingMessage,
                                                        &Eclipse::GroupedInputMappings::HandleMessage>
    EnableHandler;

typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, DisableKeyRemappingMessage,
                                                        &Eclipse::GroupedInputMappings::HandleMessage>
    DisableHandler;

typedef Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings, RawInputMessage,
                                                        &Eclipse::GroupedInputMappings::HandleMessage>
    RawHandler;

template <> inline EnableHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Eclipse::GroupedInputMappings::HandleMessage_EnableKeyRemappingMessage);
}

template <> inline DisableHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Eclipse::GroupedInputMappings::HandleMessage_DisableKeyRemappingMessage);
}

template <> inline RawHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Eclipse::GroupedInputMappings::HandleRawInput);
}

static __forceinline MessageRegistry *AsRegistry(Eclipse::GroupedInputMappings *self)
{
    return reinterpret_cast<MessageRegistry *>(self);
}

static __forceinline Eclipse::GroupedInputMappings *RegistrySelf()
{
    return reinterpret_cast<Eclipse::GroupedInputMappings *>(MessageRegistry::Get());
}

// FUNCTION: 0x008948F0
void Eclipse::GroupedInputMappings::RegisterHandler_EnableKeyRemappingMessage()
{
    EnableHandler *handler = new EnableHandler();
    if ((EnableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        EnableKeyRemappingMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EnableKeyRemappingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    AsRegistry(this)->Register(StaticClassInfo(), &EnableKeyRemappingMessage::s_classInfo, handler);
}

// FUNCTION: 0x00894970
void Eclipse::GroupedInputMappings::RegisterHandler_DisableKeyRemappingMessage()
{
    DisableHandler *handler = new DisableHandler();
    if ((DisableKeyRemappingMessage::GetType::s_guard & 1) == 0)
    {
        DisableKeyRemappingMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisableKeyRemappingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    AsRegistry(this)->Register(StaticClassInfo(), &DisableKeyRemappingMessage::s_classInfo, handler);
}

// From src/Input/0x008949F0_Eclipse_GroupedInputMappings_GroupedInputMappings.cpp
static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

// FUNCTION: 0x008949F0
Eclipse::GroupedInputMappings::~GroupedInputMappings()
{
    SmartData::IAttribute *attr = this;
    RemoveNamedMember(attr, L"RemappingError");
    RemoveNamedMember(attr, L"Mappings");
    ClearTokenObject(L"InputMappings");
    attrMap.GetValueAddress()->clear();
    actions.DeleteAll(false);
}

// FUNCTION: 0x00894B70
Messages::ClassInfo *Eclipse::GroupedInputMappings::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00894BB0
void Eclipse::GroupedInputMappings::AddMapping(const ECBase::ECString &name, unsigned int *state,
                                               const ECBase::ECString &text, const bool &flag)
{
    unsigned int key = 0;
    unsigned int first =
        InputMapper::Get()->AddEntry(&key, state, const_cast<ECBase::ECString *>(&text), const_cast<bool *>(&flag));
    unsigned int second = 0;
    second =
        InputMapper::Get()->AddEntry(&second, state, const_cast<ECBase::ECString *>(&text), const_cast<bool *>(&flag));
    GetAction(name)->AddMapperEntries(&first, &second);
}

// FUNCTION: 0x00894C40
void Eclipse::GroupedInputMappings::AddInputMapping(const ECBase::ECString &name, const unsigned int &input)
{
    int a = 0;
    int b;
    const int *inPtr = reinterpret_cast<const int *>(&input);
    a = Input::Get()->AppendBinding(reinterpret_cast<const InputWord *>(&a), inPtr);
    b = 0;
    b = Input::Get()->AppendBinding(reinterpret_cast<const InputWord *>(&b), inPtr);
    GetAction(name)->AddInputBindingEntries(&a, &b);
}

// FUNCTION: 0x00894CC0
bool Eclipse::GroupedInputMappings::SetKey(const ECBase::ECString &key, unsigned int *id, int value, bool flag)
{
    GroupedInputs *g = GetAction(key);
    if (g->IsKeyValid(id))
    {
        ECBase::ECString keyName = TakeKey((int *)id);
        g->SetKey(*reinterpret_cast<InputWord *>(id), value);
        if (flag)
        {
            if (keyName == L"" || keyName == key)
            {
                attrString.Set(*LocString(0x5eab4).GetText());
            }
            else
            {
                GroupedInputs *g2 = GetAction(keyName);
                attrString.Set(*g2->description.GetValueAddress() + L" " + *LocString(0x5eab5).GetText());
            }
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x00894ED0
bool Eclipse::GroupedInputMappings::HandleRawInput(unsigned int param)
{
    if (name != L"")
    {
        InputWord word;
        word.value = reinterpret_cast<const RawInputMessage *>(param)->inputWord;
        word.StripModifiers(&param);
        if (param != *InputWord().MakeMouse(0xd, 0))
        {
            if (param != *InputWord().MakeMouse(0xc, 0))
            {
                if (param != *InputWord().MakeKeyboard(0xdb, 0))
                {
                    if (param != *InputWord().MakeKeyboard(0xdc, 0))
                    {
                        if (param != *InputWord().MakeKeyboard(0xdd, 0))
                        {
                            if (SetKey(name, &word.value, GetAction(name)->remappingPrimary.Get() == 0, true))
                            {
                                DisableKeyRemappingMessage msg;
                                HandleMessage_DisableKeyRemappingMessage(&msg);
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

// FUNCTION: 0x00895090
void Eclipse::GroupedInputMappings::RegisterHandler_RawInputMessage()
{
    RawHandler *handler = new RawHandler();
    if ((RawInputMessage::GetType::s_guard & 1) == 0)
    {
        RawInputMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RawInputMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    AsRegistry(this)->Register(StaticClassInfo(), &RawInputMessage::s_classInfo, handler);
}

// FUNCTION: 0x008951B0
Eclipse::GroupedInputMappings::GroupedInputMappings(const GroupedInputMappings &other)
    : SmartData::SmartObject(other), attrMap(other.attrMap), attrString(other.attrString), name(other.name),
      actions(other.actions)
{
}

// FUNCTION: 0x00895270
void Eclipse::GroupedInputMappings::RegisterMessageHandlers()
{
    RegistrySelf()->RegisterHandler_RawInputMessage();
    RegistrySelf()->RegisterHandler_EnableKeyRemappingMessage();
    RegistrySelf()->RegisterHandler_DisableKeyRemappingMessage();
}

// FUNCTION: 0x008952A0
SmartData::SmartObject *Eclipse::GroupedInputMappings::Clone()
{
    return new GroupedInputMappings(*this);
}

// FUNCTION: 0x00895310
void Eclipse::GroupedInputMappings::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        Eclipse::GroupedInputMappings::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00895330
Eclipse::GroupedInputMappings::GroupedInputMappings()
    : attrMap(ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >()),
      attrString(ECBase::ECString()), actions(0)
{
    SmartData::TokenManager::Get()->RegisterToken(L"InputMappings", this);
    AddNamedMember(L"Mappings", &attrMap);
    AddNamedMember(L"RemappingError", &attrString);
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        Eclipse::GroupedInputMappings::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00895580
void Eclipse::GroupedInputMappings::LoadFromConfig(const ECBase::ECString &fileName)
{
    IniFile ini;
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        if (!(*actions.GetOrDefault(i))->hiddenFromIni)
        {
            ECBase::ECString val0(L"");
            ECBase::ECString val1(L"");
            unsigned int missing = 0;
            if (ini.ReadIniString(val0, fileName, L"Key Bindings", (*actions.GetOrDefault(i))->GetName() + L"_0"))
            {
                TakeKey((int *)InputWord().Parse(&val0));
                (*actions.GetOrDefault(i))->SetKey(*reinterpret_cast<InputWord *>(InputWord().Parse(&val0)), 0);
            }
            else
            {
                missing = 1;
            }
            if (ini.ReadIniString(val1, fileName, L"Key Bindings", (*actions.GetOrDefault(i))->GetName() + L"_1"))
            {
                TakeKey((int *)InputWord().Parse(&val1));
                (*actions.GetOrDefault(i))->SetKey(*reinterpret_cast<InputWord *>(InputWord().Parse(&val1)), 1);
            }
            else
            {
                missing |= 2;
            }
            GroupedInputs *g = *actions.GetOrDefault(i);
            g->keysToSave = missing;
        }
    }
}

// FUNCTION: 0x00895980
void Eclipse::GroupedInputMappings::SaveToConfig(const ECBase::ECString &fileName)
{
    IniFile ini;
    bool wrote = false;
    for (unsigned int i = 0; i < actions.size(); ++i)
    {
        if (!(*actions.GetOrDefault(i))->hiddenFromIni)
        {
            InputWord key0;
            (*actions.GetOrDefault(i))->GetKeyWord((int *)&key0, 0);
            InputWord key1;
            (*actions.GetOrDefault(i))->GetKeyWord((int *)&key1, 1);
            unsigned int keys = (*actions.GetOrDefault(i))->keysToSave;
            if (keys & 1)
            {
                ini.WriteIniString(key0.ToIniText(), fileName, L"Key Bindings",
                                   (*actions.GetOrDefault(i))->GetName() + L"_0");
                wrote = true;
            }
            if (keys & 2)
            {
                ini.WriteIniString(key1.ToIniText(), fileName, L"Key Bindings",
                                   (*actions.GetOrDefault(i))->GetName() + L"_1");
                wrote = true;
            }
            (*actions.GetOrDefault(i))->keysToSave = 0;
        }
    }
    if (EclipseGame::Get() != 0 && wrote)
    {
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x474b4d43, &ECBase::ECString(L"1"),
                                                                     0);
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"

// From src/Input/0x00895DC0_Eclipse_GroupedInputMappings_Get.cpp
// FUNCTION: 0x00895DC0
Eclipse::GroupedInputMappings *Eclipse::GroupedInputMappings::Get()
{
    if (g_groupedInputMappings == 0)
    {
        g_groupedInputMappings = new GroupedInputMappings();
    }
    return g_groupedInputMappings;
}
