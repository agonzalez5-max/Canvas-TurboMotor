// Reconstrucción manual de la clase Planeswalker::PWBrushDraw (heredada de PWVectorDraw)
// sizeof = 0x270 (624 bytes). Base PWVectorDraw ocupa [0x00..0x47].
struct PWBrushDraw {
  void     *vptr;              // 0x00  (vtable, apunta a _ZTV+0x10)
  __int64   base_08;           // 0x08  (PWVectorDraw)
  __int64   base_10;           // 0x10  (PWVectorDraw)
  int       origin_x;          // 0x18  (PWVectorDraw, int)
  int       origin_y;          // 0x1C  (PWVectorDraw, int)
  __int64   base_20[2];        // 0x20  (PWVectorDraw, constante 16 bytes)
  __int64   base_30;           // 0x30  (PWVectorDraw)
  __int64   base_38;           // 0x38  (PWVectorDraw)
  __int64   base_40;           // 0x40  (PWVectorDraw)

  void     *m_brushStyle;      // 0x48  shared_ptr<PWBrushStyle> (px)
  void     *m_brushStyleCtrl;  // 0x50  shared_ptr control block
  void     *m_f88;             // 0x58  shared_ptr (px)
  void     *m_f88Ctrl;         // 0x60  shared_ptr control block
  double    m_size;            // 0x68  tamaño/radio del pincel
  __int64   m_f70;             // 0x70
  int       m_f78[6];          // 0x78  (6 x 4 bytes, 120..143)
  __int64   m_f90[2];          // 0x90  (144)
  __int64   m_fA0[2];          // 0xA0  (160)
  __int64   m_fB0[2];          // 0xB0  (176)
  int       m_flag192;         // 0xC0  flag (watercolor/edge?)
  int       m_f196;            // 0xC4
  __int64   m_f200;            // 0xC8
  int       m_flag208;         // 0xD0  flag
  int       m_f212;            // 0xD4
  __int64   m_f216;            // 0xD8
  int       m_default224;      // 0xE0  default = 33
  int       m_f228;            // 0xE4
  void     *m_offscreenSet;    // 0xE8  shared_ptr<PWBrushOffscreenSet> (px)
  void     *m_offscreenSetCtrl;// 0xF0  shared_ptr control block
  __int64   m_f248;            // 0xF8
  int       m_flag256;         // 0x100 flag
  int       m_f260;            // 0x104
  double    m_scale_x;         // 0x108 default 1.0
  double    m_scale_y;         // 0x110 default 1.0
  int       m_dim_w;           // 0x118 default 1
  int       m_dim_h;           // 0x11C default 1
  __int64   m_f288[2];         // 0x120
  __int64   m_f304[2];         // 0x130
  __int64   m_f320[2];         // 0x140
  __int64   m_f336[2];         // 0x150
  int       m_f352;            // 0x160
  int       m_f356;            // 0x164
  __int64   m_f360;            // 0x168
  __int64   m_f368;            // 0x170
  void     *m_clipObj;         // 0x178 objeto de recorte
  __int64   m_sub1[8];         // 0x180 sub-objeto (384)
  __int64   m_f448;            // 0x1C0
  __int64   m_f456;            // 0x1C8
  __int64   m_f464;            // 0x1D0
  __int64   m_f472;            // 0x1D8
  __int64   m_sub2[8];         // 0x1E0 sub-objeto (480)
  __int64   m_f544[2];         // 0x220
  __int64   m_f560[2];         // 0x230
  __int64   m_f576[2];         // 0x240
  __int64   m_points[2];       // 0x250 acumulador de puntos (begin/end)
  __int64   m_f608;            // 0x260
  int       m_flag616;         // 0x268 flag
  int       m_f620;            // 0x26C (padding)
};
