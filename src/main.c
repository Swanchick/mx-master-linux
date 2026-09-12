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

  struct uinput_setup usetup = {
      .name = "Kyryl's Virtual Mouse",
      .id =
          {
              .bustype = BUS_USB,
              .vendor = 0x1234,
              .product = 0x5678,
              .version = 1,
          },
  };

  int ufd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
  if (ufd < 0) {
    close(fd);
    ioctl(fd, EVIOCGRAB, 0);
    return 1;
  }

  ioctl(ufd, UI_SET_EVBIT, EV_KEY);
  ioctl(ufd, UI_SET_EVBIT, EV_REL);

  ioctl(ufd, UI_SET_KEYBIT, BTN_LEFT);
  ioctl(ufd, UI_SET_KEYBIT, BTN_RIGHT);
  ioctl(ufd, UI_SET_KEYBIT, BTN_MIDDLE);
  ioctl(ufd, UI_SET_KEYBIT, BTN_SIDE);
  ioctl(ufd, UI_SET_KEYBIT, BTN_EXTRA);

  ioctl(ufd, UI_SET_RELBIT, REL_X);
  ioctl(ufd, UI_SET_RELBIT, REL_Y);

  ioctl(ufd, UI_DEV_SETUP, &usetup);
  ioctl(ufd, UI_DEV_CREATE);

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
    }

    write(ufd, &ev, sizeof(ev));
  }

  ioctl(fd, EVIOCGRAB, 0);

  ioctl(ufd, UI_DEV_DESTROY);
  close(ufd);

  close(fd);
  return 0;
}
