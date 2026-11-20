class AnimModelInstance; class AnimModelLods { public: void* unk0; AnimModelInstance* currentModel; };
class AnimBase { public: char pad0[0x18]; AnimModelLods* modelLods; bool ApplyModelOpacity(AnimModelInstance*, float, bool); void SetOpacity(float a, bool b);  };

// FUNCTION: 0x00A61900
void AnimBase::SetOpacity(float a, bool b) { AnimModelInstance* m = ((AnimModelLods* volatile&)modelLods)->currentModel; ApplyModelOpacity(m,a,b); }
