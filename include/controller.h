#pragma once
#include "mouse.h"
#include "result.h"
#include "virtual_device.h"

struct Controller {
        struct Mouse mouse;
        struct VirtualDevice virtual_device;
        enum Result (*functions[3])(struct Controller *controller,
                                    enum RelativeType relative_type);
};

enum Result controller_new(struct Controller *self, const char *mouse_path,
                           const char *virtual_device_path);

enum Result controller_process(struct Controller *self);

void controller_close(struct Controller *self);
