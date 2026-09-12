#include "mouse_device.h"
#include <stdint.h>

struct MxMasterMouse {
  uint32_t device_fd;
  struct MouseDevice mouse_device;
};

uint32_t MxMasterMouse_Open(struct MxMasterMouse *self, const char *filepath);

uint32_t MxMasterMouse_Start(struct MxMasterMouse *self);

void MxMasterMouse_Close(struct MxMasterMouse *self);
