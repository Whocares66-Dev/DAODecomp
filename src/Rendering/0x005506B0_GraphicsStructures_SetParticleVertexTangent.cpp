struct Vec3 {
  float x, y, z;
};

struct Vec4 {
  float x, y, z, w;
};

class GraphicsStructures {
public:
  Vec3 position;
  Vec4 texcoord;
  unsigned int colour;
  Vec3 normal;
  Vec3 binormal;
  Vec3 tangent;

  void SetParticleVertexTangent(void *pos, void *uv, unsigned int colour,
                                void *tangent, void *binormal, void *normal);
};

// FUNCTION: 0x005506B0
void GraphicsStructures::SetParticleVertexTangent(void *pos, void *uv,
                                                  unsigned int colour,
                                                  void *tangent, void *binormal,
                                                  void *normal) {
  Vec3 *p = (Vec3 *)pos;
  float z = p->z;
  float y = p->y;
  float x = p->x;
  this->position.x = x;
  this->position.y = y;
  this->position.z = z;

  Vec4 *u = (Vec4 *)uv;
  float w = u->w;
  float uz = u->z;
  float uy = u->y;
  float ux = u->x;
  this->texcoord.x = ux;
  this->colour = colour;
  this->texcoord.y = uy;
  this->texcoord.z = uz;
  this->texcoord.w = w;

  Vec3 *nn = (Vec3 *)normal;
  float nz = nn->z;
  float ny = nn->y;
  float nx = nn->x;
  this->normal.x = nx;
  this->normal.y = ny;
  this->normal.z = nz;

  Vec3 *bb = (Vec3 *)binormal;
  float bz = bb->z;
  float by = bb->y;
  float bx = bb->x;
  this->binormal.x = bx;
  this->binormal.y = by;
  this->binormal.z = bz;

  Vec3 *tt = (Vec3 *)tangent;
  float tz = tt->z;
  float ty = tt->y;
  float tx = tt->x;
  this->tangent.x = tx;
  this->tangent.y = ty;
  this->tangent.z = tz;
}
