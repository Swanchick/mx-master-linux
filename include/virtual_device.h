#pragma once
#include "mouse.h"
#include "result.h"
#include <unistd.h>

struct VirtualDevice {
        ssize_t fd;
};

enum Result virtual_device_new(struct VirtualDevice *self,
                               const char *file_path);

void virtual_device_write(struct VirtualDevice *self, struct Mouse *mouse);

void virtual_device_move_right(struct VirtualDevice *self);
void virtual_device_move_top(struct VirtualDevice *self);
void virtual_device_move_left(struct VirtualDevice *self);
void virtual_device_move_bottom(struct VirtualDevice *self);

void virtual_device_close(struct VirtualDevice *self);
