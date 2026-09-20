#include "mouse.h"
#include "result.h"
#include <fcntl.h>
#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <linux/uinput.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <unistd.h>

#define MIN_DIFFERENCE 3

static void set_mouse_block(ssize_t fd, uint8_t block) {
        ioctl(fd, EVIOCGRAB, block);
}

static enum ActionResult process_key_input(struct Mouse *self) {
        uint16_t code = self->event.code;
        uint16_t value = self->event.value;

        if (code != BTN_BACK && code != BTN_FORWARD) {
                return ACTION_NONBLOCK;
        }

        if (self->event.value == 0) {
                self->action.button_type = BUTTON_NONE;
                return ACTION_NONBLOCK;
        }

        switch (code) {
        case BTN_BACK:
                self->action.button_type = BUTTON_PAD;
                break;
        case BTN_FORWARD:
                self->action.button_type = BUTTON_FRONT;
        }

        return ACTION_BLOCK;
}

static enum ActionResult process_relative_input(struct Mouse *self) {
        uint16_t code = self->event.code;
        int16_t value = self->event.value;

        if (!(code == REL_X || code == REL_Y)) {
                return ACTION_NONBLOCK;
        }

        if (self->action.button_type == BUTTON_NONE) {
                return ACTION_NONBLOCK;
        }

        if (code == REL_X && value > MIN_DIFFERENCE) {
                self->action.relative_type = REL_RIGHT;
        } else if (code == REL_X && value < -MIN_DIFFERENCE) {
                self->action.relative_type = REL_LEFT;
        } else if (code == REL_Y && value > MIN_DIFFERENCE) {
                self->action.relative_type = REL_BOTTOM;
        } else if (code == REL_Y && value < -MIN_DIFFERENCE) {
                self->action.relative_type = REL_TOP;
        }

        return ACTION_BLOCK;
}

static enum ActionResult process_input(struct Mouse *self) {
        switch (self->event.type) {
        case EV_KEY:
                return process_key_input(self);
        case EV_REL:
                return process_relative_input(self);
        }

        return ACTION_NONBLOCK;
}

enum Result mouse_new(struct Mouse *self, const char *file_path) {
        self->fd = open(file_path, O_RDONLY);
        if (self->fd < 0) {
                fprintf(stderr, "Cannot find mouse device!\n");
                return RESULT_ERROR;
        }

        set_mouse_block(self->fd, 1);

        return RESULT_OK;
}

enum ActionResult mouse_process_input(struct Mouse *self) {
        ssize_t event_size = read(self->fd, &self->event, sizeof(self->event));
        if (event_size < 0) {
                return ACTION_ERROR;
        }

        if (event_size != sizeof(self->event)) {
                return ACTION_NONBLOCK;
        }

        return process_input(self);
}

uint8_t mouse_is_action_ready(struct Mouse *self) {
        return (self->action.relative_type != REL_NONE &&
                self->action.button_type != BUTTON_NONE);
}

void mouse_reset_action(struct Mouse *self) {
        self->action.button_type = BUTTON_NONE;
        self->action.relative_type = REL_NONE;
}

void mouse_close(struct Mouse *self) {
        set_mouse_block(self->fd, 0);
        close(self->fd);
}
