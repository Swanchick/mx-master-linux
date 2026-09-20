#pragma once
#include "mouse.h"
#include "result.h"
#include <stdint.h>
#include <sys/types.h>
#include <unistd.h>

struct VirtualDevice {
        ssize_t fd;
};

enum Result virtual_device_new(struct VirtualDevice *self,
                               const char *file_path);

void virtual_device_write(struct VirtualDevice *self, struct Mouse *mouse);

void virtual_device_execute(struct VirtualDevice *self, uint16_t *codes,
                            size_t n);

void virtual_device_close(struct VirtualDevice *self);
