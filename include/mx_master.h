#include "mouse_device.h"
#include "mouse_state.h"
#include <stdint.h>

struct MxMasterMouse {
  uint32_t device_fd;
  struct MouseDevice mouse_device;
  struct MouseState mouse_state;
};

uint32_t MxMasterMouse_Open(struct MxMasterMouse *self, const char *devicepath);

uint32_t MxMasterMouse_Start(struct MxMasterMouse *self);
uint32_t MxMasterMouse_Loop(struct MxMasterMouse *self);

void MxMasterMouse_Close(struct MxMasterMouse *self);
