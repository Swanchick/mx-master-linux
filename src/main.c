#include "controller.h"

int main() {
        struct Controller controller = {0};
        controller_new(&controller, "/dev/input/event9", "/dev/uinput");
        controller_process(&controller);

        controller_close(&controller);

        return 0;
}
