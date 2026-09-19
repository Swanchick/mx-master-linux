#include "virtual_device.h"
#include "result.h"
#include <fcntl.h>
#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <linux/uinput.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <unistd.h>

static void virtual_device_setup(ssize_t fd) {
        struct uinput_setup usetup = {.name = "Virtual MX Mouse",
                                      .id = {
                                          .bustype = BUS_USB,
                                          .vendor = 0x6767,
                                          .product = 0x6969,
                                          .version = 1,
                                      }};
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
        ioctl(fd, UI_SET_RELBIT, REL_WHEEL);
        ioctl(fd, UI_SET_RELBIT, REL_WHEEL_HI_RES);

        ioctl(fd, UI_DEV_SETUP, &usetup);
        ioctl(fd, UI_DEV_CREATE);
}

static void virtual_device_press(struct VirtualDevice *self, uint16_t code,
                                 int32_t value) {
        struct input_event event = {0};
        event.type = EV_KEY;
        event.code = code;
        event.value = value;

        write(self->fd, &event, sizeof(event));
}

static void virtual_device_sync(struct VirtualDevice *self) {
        struct input_event event = {0};
        event.type = EV_SYN;
        event.code = SYN_REPORT;
        event.value = 0;

        write(self->fd, &event, sizeof(event));
}

enum Result virtual_device_new(struct VirtualDevice *self,
                               const char *file_path) {
        self->fd = open(file_path, O_WRONLY | O_NONBLOCK);

        if (self->fd < 0) {
                fprintf(stderr, "Cannot create virtual device!\n");
                return RESULT_ERROR;
        }

        virtual_device_setup(self->fd);
        return RESULT_OK;
}

void virtual_device_write(struct VirtualDevice *self, struct Mouse *mouse) {
        write(self->fd, &mouse->event, sizeof(mouse->event));
}

void virtual_device_move_right(struct VirtualDevice *self) {
        virtual_device_press(self, KEY_LEFTCTRL, 1);
        virtual_device_press(self, KEY_LEFTMETA, 1);
        virtual_device_press(self, KEY_RIGHT, 1);
        virtual_device_sync(self);

        virtual_device_press(self, KEY_LEFTCTRL, 0);
        virtual_device_press(self, KEY_LEFTMETA, 0);
        virtual_device_press(self, KEY_RIGHT, 0);
        virtual_device_sync(self);
}

void virtual_device_move_top(struct VirtualDevice *self) {
        virtual_device_press(self, KEY_LEFTMETA, 1);
        virtual_device_press(self, KEY_W, 1);
        virtual_device_sync(self);

        virtual_device_press(self, KEY_LEFTMETA, 0);
        virtual_device_press(self, KEY_W, 0);
        virtual_device_sync(self);
}

void virtual_device_move_left(struct VirtualDevice *self) {
        virtual_device_press(self, KEY_LEFTCTRL, 1);
        virtual_device_press(self, KEY_LEFTMETA, 1);
        virtual_device_press(self, KEY_LEFT, 1);
        virtual_device_sync(self);

        virtual_device_press(self, KEY_LEFTCTRL, 0);
        virtual_device_press(self, KEY_LEFTMETA, 0);
        virtual_device_press(self, KEY_LEFT, 0);
        virtual_device_sync(self);
}

void virtual_device_move_bottom(struct VirtualDevice *self) {
        // No action here!
}

void virtual_device_close(struct VirtualDevice *self) {
        ioctl(self->fd, UI_DEV_DESTROY);
        close(self->fd);
}
