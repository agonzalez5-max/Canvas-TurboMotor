struct 3DCOpenGLBufferManager {
  void *vptr;
};

struct 3DCOpenGLRenderer {
  void *vptr;
  void *m_glCtx;
  void *m_glCtxCtrl;
  void *m_renderer;
  void *m_rendererCtrl;
  int m_drawCount;
  int m_f2C;
};

struct 3DCOpenGLRenderingManager {
  void *vptr;
  void *m_bufferManager;
  void *m_bufferManagerCtrl;
  void *m_renderer;
  void *m_rendererCtrl;
};

struct CanvasModel {
  void *vptr;
  __int64 f08[147];
};

struct CanvasView {
  void *vptr;
  __int64 f08[107];
};

struct CanvasOpenGLView {
  void *vptr;
  __int64 f08[118];
};

struct CanvasController {
  void *vptr;
  __int64 f08[79];
};

struct Canvas {
  void *vptr;
  __int64 f08[49];
};

struct CanvasNode {
  void *vptr;
  __int64 f08[36];
};

struct CanvasItemBase {
  void *vptr;
  __int64 f08[71];
};
