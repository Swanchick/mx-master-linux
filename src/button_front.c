#include "controller.h"
#include "result.h"
#include <linux/input-event-codes.h>

static void move_right(struct Controller *controller) {
        uint16_t codes[2] = {KEY_LEFTMETA, KEY_RIGHT};
        virtual_device_execute(&controller->virtual_device, codes, 3);
}

static void move_left(struct Controller *controller) {
        uint16_t codes[2] = {KEY_LEFTMETA, KEY_LEFT};
        virtual_device_execute(&controller->virtual_device, codes, 3);
}

static void move_top(struct Controller *controller) {
        uint16_t codes[2] = {KEY_LEFTMETA, KEY_UP};
        virtual_device_execute(&controller->virtual_device, codes, 2);
}

static void move_bottom(struct Controller *controller) {
        uint16_t codes[2] = {KEY_LEFTMETA, KEY_DOWN};
        virtual_device_execute(&controller->virtual_device, codes, 2);
}

enum Result button_front(struct Controller *controller,
                         enum RelativeType relative_type) {
        switch (relative_type) {
        case REL_RIGHT:
                move_right(controller);
                break;
        case REL_TOP:
                move_top(controller);
                break;
        case REL_LEFT:
                move_left(controller);
                break;
        case REL_BOTTOM:
                move_bottom(controller);
                break;
        default:
                break;
        }

        return RESULT_OK;
}
