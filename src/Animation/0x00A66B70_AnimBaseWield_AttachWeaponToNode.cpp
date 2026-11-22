// Candidate for 0x00A66B70 AnimBaseWield::AttachWeaponToNode.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t buf[8]; int size, capacity, allocator;
};
}

class __declspec(align(16)) Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    Quaternion* Conjugate(Quaternion* __restrict out);
    float* GetYAxis(float* out);
    static void* RotateVector(void* out, Quaternion* q, float* v);
};

class Vector3 {
public:
    static void* Scale3(void* out, const float* v, float s);
};

class ModelNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual ModelNode* FindNode(void* name);
    virtual void GetNodeQuat(Quaternion* q);
};

class AnimModel {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48();
    virtual ModelNode* GetRootNode();
};

class AnimModelLods {
public:
    int pad0;
    AnimModel* currentModel;
};

class ObjectNode {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void AttachToObjectNode(ModelNode* model, ModelNode* target, void* name, void* offset, unsigned int flag);
};

namespace GraphicsStructures {
class Object {
public:
    void ReleaseDependencies();
    char pad0[8];
    ObjectNode node;
};
}

class CRules {
public:
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
    bool GetBool(int table, unsigned int row, unsigned int column, unsigned char* out);
};

extern CRules* g_rules;


namespace Math {
bool IsWithinTolerance(float a, float b, float tol);
}

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x230 - 0x1c];
    void* GetOrientation(void* outQuat);
};

class AnimBaseWield : public AnimBase {
public:
    char* GetWeapon(int slot);
    bool AttachWeaponToNode(unsigned int slot, unsigned int lods, unsigned short p3, char p4, unsigned int p5, unsigned int p6);
    AnimModelLods* weaponLods[2];
    int weaponAttachIndex[2];
};

// FUNCTION: 0x00A66B70
bool AnimBaseWield::AttachWeaponToNode(unsigned int slot, unsigned int lods, unsigned short p3, char p4, unsigned int p5, unsigned int p6)
{
    static float s_defaultWeaponOffset = 0.019999999552965164f;
    static float s_femaleWeaponOffsetScale = 0.20000000298023224f;
    if (slot - 3U <= 1) {
        char* w = GetWeapon((int)slot);
        if (w != 0) {
            GraphicsStructures::Object* obj = (GraphicsStructures::Object*)(w - 8);
            if (obj != 0) {
                std::wstring name;
                g_rules->GetString(0x5b, (unsigned int)lods, 0x90028895, &name);
                AnimModel* model = modelLods->currentModel;
                if (model != 0) {
                    ModelNode* root = model->GetRootNode();
                    if (root != 0) {
                        ModelNode* target = root->FindNode(&name);
                        if (target != 0) {
                            float c0 = 0.0f;
                            unsigned char b = 0;
                            g_rules->GetBool(0x5b, (unsigned int)lods, 0x15a045b8, &b);
                            if (b) {
                                c0 = 0.0f;
                                g_rules->GetFloat(2, p3, 0x15a045b8, &c0);
                                if (p4 == 2) {
                                    c0 = s_femaleWeaponOffsetScale * c0;
                                }
                                float bc = s_defaultWeaponOffset;
                                g_rules->GetFloat(6, p5, 0x15a045b8, &bc);
                                float b4 = 0.0f;
                                g_rules->GetFloat(6, p6, 0x15a045b8, &b4);
                                c0 = bc + c0 + b4;
                            }
                            float off[4] = {0,0,0,1};
                            off[0] = 0.0f;
                            off[1] = 0.0f;
                            off[2] = 0.0f;
                            off[3] = 1.0f;
                            if (!Math::IsWithinTolerance(c0, 0.0f, 1e-06f)) {
                                Quaternion q;
                                q.x = 0.0f;
                                q.y = 0.0f;
                                q.z = 0.0f;
                                q.w = 1.0f;
                                target->GetNodeQuat(&q);
                                float s = c0;
                                float axis[4];
                                float tmp[4];
                                float cj[4];
                                float rot[4];
                                float sc[4];
                                float* sp = (float*)Vector3::Scale3(sc, (float*)Quaternion::RotateVector(rot, q.Conjugate((Quaternion*)cj), ((Quaternion*)GetOrientation(tmp))->GetYAxis(axis)), s);
                                ((int*)off)[0] = ((int*)sp)[0];
                                ((int*)off)[1] = ((int*)sp)[1];
                                ((int*)off)[2] = ((int*)sp)[2];
                                off[3] = 1.0f;
                            }
                            obj->ReleaseDependencies();
                            obj->node.AttachToObjectNode(root, target, &name, off, 0);
                            weaponAttachIndex[slot - 3] = lods;
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}
