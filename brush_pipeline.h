struct PWBrushToolStroke {
  void *vptr;
  PWBrushDraw *m_draw;
  void *m_drawCtrl;
  __int64 f18[10];
  __int64 f68[8];
  double m_progress;
  __int64 fB0;
  __int64 fB8;
  __int64 fC0[16];
  __int64 f140[4];
};

struct PWBrushVelocityMeasure {
  void *vptr;
  int f08;
  int f0C;
  double m_maxVelocity;
  __int64 f18[14];
  __int64 f88;
};

struct PWBrushTrackingCollect {
  void *vptr;
  void *f08;
  void *f10;
  int f18;
  int f1C;
  void *f20;
  void *f28;
};

struct PWBrushTool {
  void *vptr;
  __int64 f08[43];
  __int64 f160[63];
};

struct PWBrushTrackingTool {
  void *vptr;
  __int64 f08[121];
  __int64 m_dispatcher;
  __int64 f3D8[3];
  PWBrushTrackingCollect *m_tracking;
  __int64 f3F8[7];
  int m_state430;
  int m_state434;
  int m_state438;
  int m_state43C;
};
