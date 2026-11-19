class Core { public: int unk0; unsigned int* first; unsigned int* last; template<class T> void VectorRemoveValue(T value); };

class CCObject { public: int pad0[0x42]; Core attachedIds; void RemoveAttachedObject(unsigned int objectId); };
// FUNCTION: 0x006983D0
void CCObject::RemoveAttachedObject(unsigned int objectId) {
 Core* ids = &attachedIds; unsigned int* p = ids->first; unsigned int n = 0; if (p) n = ids->last - p; if (n) ids->VectorRemoveValue<void*>(&objectId);
}
