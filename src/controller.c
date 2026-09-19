#include "controller.h"
#include "mouse.h"
#include "result.h"
#include "virtual_device.h"
#include <stdio.h>
#include <unistd.h>

static void controller_process_input(struct Controller *self) {
        if (!mouse_is_action_ready(&self->mouse)) {
                return;
        }

        struct Action *action = &self->mouse.action;

        if (action->button_type == BUTTON_PAD &&
            action->relative_type == REL_RIGHT) {
                virtual_device_move_right(&self->virtual_device);
        } else if (action->button_type == BUTTON_PAD &&
                   action->relative_type == REL_TOP) {
                virtual_device_move_top(&self->virtual_device);
        } else if (action->button_type == BUTTON_PAD &&
                   action->relative_type == REL_LEFT) {
                virtual_device_move_left(&self->virtual_device);
        } else if (action->button_type == BUTTON_PAD &&
                   action->relative_type == REL_BOTTOM) {
                virtual_device_move_bottom(&self->virtual_device);
        }

        mouse_reset_action(&self->mouse);
}

enum Result controller_new(struct Controller *self, const char *mouse_path,
                           const char *virtual_device_path) {
        if (mouse_new(&self->mouse, mouse_path) != RESULT_OK) {
                return RESULT_ERROR;
        }

        struct VirtualDevice virtual_device = {0};

        if (virtual_device_new(&self->virtual_device, virtual_device_path) !=
            RESULT_OK) {
                mouse_close(&self->mouse);
                return RESULT_ERROR;
        }

        printf("MX Mouse started...\n");

        return RESULT_OK;
}

enum Result controller_process(struct Controller *self) {
        while (1) {
                enum ActionResult res = mouse_process_input(&self->mouse);
                switch (res) {
                case ACTION_BLOCK:
                        controller_process_input(self);
                        break;
                case ACTION_NONBLOCK:
                        virtual_device_write(&self->virtual_device,
                                             &self->mouse);
                        break;
                case ACTION_ERROR:
                        return RESULT_ERROR;
                }
        }
}

void controller_close(struct Controller *self) {
        mouse_close(&self->mouse);
        virtual_device_close(&self->virtual_device);
}
