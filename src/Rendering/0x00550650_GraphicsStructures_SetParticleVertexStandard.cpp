class GraphicsStructures {
public:
  void SetParticleVertexStandard(void *pos, void *uv, unsigned int col);
  float position[3];
  float texcoord[4];
  unsigned int colour;
};

// FUNCTION: 0x00550650
void GraphicsStructures::SetParticleVertexStandard(void *pos, void *uv,
                                                   unsigned int col) {
  float *p = (float *)pos;
  float *u = (float *)uv;
  float a = p[2];
  float b = p[1];
  position[0] = p[0];
  position[1] = b;
  position[2] = a;
  float c = u[3];
  float d = u[2];
  float e = u[1];
  texcoord[0] = u[0];
  colour = col;
  texcoord[1] = e;
  texcoord[2] = d;
  texcoord[3] = c;
}
