#include "button_front.h"
#include "button_pad.h"
#include "controller.h"
#include "mouse.h"
#include "result.h"
#include <stdio.h>

#define MOUSE_FILE "/dev/input/event7"

enum Result button_none(struct Controller *controller,
                        enum RelativeType relative_type) {

        return RESULT_OK;
}

int main() {
        struct Controller controller = {0};
        controller_new(&controller, MOUSE_FILE, "/dev/uinput");
        controller.functions[BUTTON_NONE] = button_none;
        controller.functions[BUTTON_PAD] = button_pad;
        controller.functions[BUTTON_FRONT] = button_front;

        controller_process(&controller);

        controller_close(&controller);

        return 0;
}
