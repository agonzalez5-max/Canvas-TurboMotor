struct PWElement {
  void *vptr;
  int m_kind;
  int m_pad;
  __int64 m_id;
  __int64 m_ref;
  __int64 m_name[2];
  __int64 m_ref2;
  __int64 m_name2[2];
  __int64 m_childrenHead;
  __int64 m_childrenTail;
  __int64 m_f48;
  __int64 m_f50;
};

struct PWModel {
  void *vptr;
  void *m_ctx;
  void *m_ctxCtrl;
  __int64 m_listHead;
  __int64 m_listTail;
  __int64 f28[8];
};

struct PWUndoModel {
  void *vptr;
  void *m_ctx;
  void *m_ctxCtrl;
  __int64 m_listHead;
  __int64 m_listTail;
  __int64 f28[10];
  __int64 m_undoBuf;
  __int64 m_undoBuf2;
  int m_flag70;
  int m_pad74;
  __int64 f78[3];
  __int64 m_dispatcher;
  __int64 f98[4];
  __int64 m_undoLimit;
  __int64 fD0[1];
};

struct PWDoCommand {
  void *vptr;
  int m_typeId;
  int m_pad;
  __int64 f10[6];
  __int64 m_execHeader;
  int m_f48;
  int m_pad4C;
};

struct PWController {
  void *vptr;
  __int64 f08[11];
};

struct PWView {
  void *vptr;
  __int64 f08[99];
};
