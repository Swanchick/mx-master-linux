#include <fcntl.h>
#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <linux/uinput.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

int main() {
        int fd = open("/dev/input/event9", O_RDONLY);

        if (fd < 0) {
                fprintf(stderr, "Cannot open device\n");
                return 1;
        }

        if (ioctl(fd, EVIOCGRAB, 1) < 0) {
                fprintf(stderr, "Cannot control device\n");
                return 1;
        }

        struct input_event ev;

        int ufd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
        if (ufd < 0) {
                close(fd);
                ioctl(fd, EVIOCGRAB, 0);
                return 1;
        }

        int dx = 0;
        int dy = 0;

        while (1) {
                ssize_t n = read(fd, &ev, sizeof(ev));
                if (n < 0) {
                        fprintf(stderr, "Cannot get data from device\n");
                        break;
                }

                if (n != sizeof(ev)) {
                        continue;
                }

                if (ev.type == EV_KEY) {
                        if (ev.code == BTN_BACK) {
                                printf("Button back click\n");
                        } else if (ev.code == BTN_FORWARD) {
                                printf("Button forward click\n");
                        }
                } else if (ev.type == EV_REL) {
                        if (ev.code == REL_X) {
                                dx = ev.value;
                        } else if (ev.code == REL_Y) {
                                dy = ev.value;
                        }
                }

                write(ufd, &ev, sizeof(ev));
        }

        ioctl(fd, EVIOCGRAB, 0);

        ioctl(ufd, UI_DEV_DESTROY);
        close(ufd);

        close(fd);
        return 0;
}
