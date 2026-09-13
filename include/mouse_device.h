#include <stdint.h>

#define VIRTUAL_FILE "/dev/uinput"

struct MouseDevice {
  uint32_t fd;
};

uint32_t MouseDevice_Open(struct MouseDevice *self, const char *devicepath);

void MouseDevice_OpenVirtualDesktops(struct MouseDevice *self);
void MouseDevice_SlideRight(struct MouseDevice *self);
void MouseDevice_SlideLeft(struct MouseDevice *self);

void MouseDevice_Close(struct MouseDevice *self);
