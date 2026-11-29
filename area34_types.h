struct BrushParameterEffector {
  void *vptr;
  int m_type;
  int m_pad;
  __int64 m_curve[2];
  int m_f1C;
  int m_f20;
  __int64 f28[5];
};

struct BrushEffectorGraphData {
  void *vptr;
  __int64 f08[46];
};

struct BrushHardnessEffect {
  void *vptr;
  __int64 f08;
  int m_bitmask;
  int m_index;
  double m_value;
  int m_f20;
  int m_pad24;
  __int64 f28[7];
};

struct BrushWaterEdge {
  void *vptr;
  __int64 f08[46];
};

struct BrushBlur {
  void *vptr;
  __int64 f08[25];
};

struct BrushFixedSpray {
  void *vptr;
  __int64 f08[16];
};
