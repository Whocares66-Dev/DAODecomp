namespace std {
template <class T> struct vector {
  bool empty();
};
} // namespace std

class GraphicsStructures {
public:
  virtual void vf00();
  virtual void vf04();
  virtual void vf08();
  virtual void vf0C();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1C();
  virtual void vf20(void *variant);
  virtual void vf24();
  virtual void vf28();
  virtual void vf2C(void *lightmaps);

  static void __cdecl
  ApplyLightmapsOrTextureVariant(void *object, void *lightmaps, void *variant);
};

// FUNCTION: 0x00573380
void __cdecl GraphicsStructures::ApplyLightmapsOrTextureVariant(void *object,
                                                                void *lightmaps,
                                                                void *variant) {
  if (lightmaps != 0) {
    if (!((std::vector<int> *)lightmaps)->empty()) {
      ((GraphicsStructures *)object)->vf2C(lightmaps);
      return;
    }
  }
  if (*(int *)((char *)variant + 0x14) != 0) {
    ((GraphicsStructures *)object)->vf20(variant);
  }
}
