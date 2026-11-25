struct PWBrushParameterEffector {
  void *vptr;
  int m_type;
  int m_pad;
  __int64 m_curve[2];
  int m_f1C;
  int m_f20;
  __int64 f28[5];
};

struct PWBrushEffectorGraphData {
  void *vptr;
  __int64 f08[46];
};

struct PWBrushHardnessEffect {
  void *vptr;
  __int64 f08;
  int m_bitmask;
  int m_index;
  double m_value;
  int m_f20;
  int m_pad24;
  __int64 f28[7];
};

struct PWBrushWaterEdge {
  void *vptr;
  __int64 f08[46];
};

struct PWBrushBlur {
  void *vptr;
  __int64 f08[25];
};

struct PWBrushFixedSpray {
  void *vptr;
  __int64 f08[16];
};
