#include <fcntl.h>
#include <linux/uinput.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "constants.h"
#include "mouse_device.h"

void MouseDevice_SetupDevice(uint32_t fd) {
  struct uinput_setup usetup = {
      .name = "Kyryl's Virtual Mouse",
      .id =
          {
              .bustype = BUS_USB,
              .vendor = 0x1234,
              .product = 0x5678,
              .version = 1,
          },
  };

  ioctl(fd, UI_SET_EVBIT, EV_KEY);
  ioctl(fd, UI_SET_EVBIT, EV_REL);

  ioctl(fd, UI_SET_KEYBIT, BTN_LEFT);
  ioctl(fd, UI_SET_KEYBIT, BTN_RIGHT);
  ioctl(fd, UI_SET_KEYBIT, BTN_MIDDLE);
  ioctl(fd, UI_SET_KEYBIT, BTN_SIDE);
  ioctl(fd, UI_SET_KEYBIT, BTN_EXTRA);

  ioctl(fd, UI_SET_KEYBIT, KEY_LEFTMETA);
  ioctl(fd, UI_SET_KEYBIT, KEY_LEFTCTRL);
  ioctl(fd, UI_SET_KEYBIT, KEY_LEFT);
  ioctl(fd, UI_SET_KEYBIT, KEY_RIGHT);
  ioctl(fd, UI_SET_KEYBIT, KEY_W);

  ioctl(fd, UI_SET_RELBIT, REL_X);
  ioctl(fd, UI_SET_RELBIT, REL_Y);

  ioctl(fd, UI_DEV_SETUP, &usetup);
  ioctl(fd, UI_DEV_CREATE);
}

uint32_t MouseDevice_Open(struct MouseDevice *self, const char *devicepath) {
  self->fd = open(devicepath, O_WRONLY | O_NONBLOCK);
  if (self->fd < 0) {
    return ERROR;
  }

  MouseDevice_SetupDevice(self->fd);

  return SUCCESS;
}

void MouseDevice_SendKey(struct MouseDevice *self, uint8_t key,
                         uint32_t value) {
  struct input_event ev = {0};
  ev.type = EV_KEY;
  ev.code = key;
  ev.value = value;
  write(self->fd, &ev, sizeof(ev));

  ev.type = EV_SYN;
  ev.code = SYN_REPORT;
  ev.value = 0;
  write(self->fd, &ev, sizeof(ev));
}

void MouseDevice_Close(struct MouseDevice *self) {
  ioctl(self->fd, UI_DEV_DESTROY);
  close(self->fd);
}
