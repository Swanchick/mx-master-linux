#include <fcntl.h>

#include "constants.h"
#include "mx_master.h"

uint32_t MxMasterMouse_Open(struct MxMasterMouse *self,
                            const char *devicepath) {
  self->device_fd = open(devicepath, O_RDONLY);

  if (self->device_fd < 0) {
    return ERROR;
  }

  return SUCCESS;
}
