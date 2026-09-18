#include "controller.h"
#include "mouse.h"
#include "result.h"
#include "virtual_device.h"
#include <stdio.h>

enum Result controller_new(struct Controller *self, const char *mouse_path,
                           const char *virtual_device_path) {
        if (mouse_new(&self->mouse, mouse_path) != RESULT_OK) {
                fprintf(stderr, "Cannot find mouse device!\n");
                return RESULT_ERROR;
        }

        if (virtual_device_new(&self->virtual_device, virtual_device_path) !=
            RESULT_OK) {
                mouse_close(&self->mouse);
                fprintf(stderr, "Cannot create virtual device!\n");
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
                        break;
                case ACTION_NONBLOCK:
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
