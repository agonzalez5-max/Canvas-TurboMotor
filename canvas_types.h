struct PW3DCOpenGLBufferManager {
  void *vptr;
};

struct PW3DCOpenGLRenderer {
  void *vptr;
  void *m_glCtx;
  void *m_glCtxCtrl;
  void *m_renderer;
  void *m_rendererCtrl;
  int m_drawCount;
  int m_f2C;
};

struct PW3DCOpenGLRenderingManager {
  void *vptr;
  void *m_bufferManager;
  void *m_bufferManagerCtrl;
  void *m_renderer;
  void *m_rendererCtrl;
};

struct PWCanvasModel {
  void *vptr;
  __int64 f08[147];
};

struct PWCanvasView {
  void *vptr;
  __int64 f08[107];
};

struct PWCanvasOpenGLView {
  void *vptr;
  __int64 f08[118];
};

struct PWCanvasController {
  void *vptr;
  __int64 f08[79];
};

struct PWCanvas {
  void *vptr;
  __int64 f08[49];
};

struct PWCanvasNode {
  void *vptr;
  __int64 f08[36];
};

struct PWCanvasItemBase {
  void *vptr;
  __int64 f08[71];
};
