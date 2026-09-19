#pragma once
#include "result.h"
#include <linux/input.h>
#include <stdint.h>
#include <unistd.h>

enum RelativeType {
        REL_NONE,
        REL_RIGHT,
        REL_LEFT,
        REL_TOP,
        REL_BOTTOM,
};

enum ButtonType {
        BUTTON_NONE,
        BUTTON_PAD,
        BUTTON_FRONT,
};

enum ActionResult {
        ACTION_BLOCK,
        ACTION_NONBLOCK,
        ACTION_ERROR,
};

struct Action {
        enum ButtonType button_type;
        enum RelativeType relative_type;
};

struct Mouse {
        ssize_t fd;
        struct Action action;
        struct input_event event;
};

enum Result mouse_new(struct Mouse *self, const char *file_path);
enum ActionResult mouse_process_input(struct Mouse *self);
uint8_t mouse_is_action_ready(struct Mouse *self);
void mouse_reset_action(struct Mouse *self);
void mouse_close(struct Mouse *self);
