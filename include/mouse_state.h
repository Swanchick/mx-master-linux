#include <stdint.h>

struct MouseState {
  uint8_t pad;
  uint8_t forward;
  uint8_t dx;
  uint8_t dy;
};

void MouseState_Update(struct MouseState *self, uint8_t pad, uint8_t forward,
                       uint8_t dx, uint8_t dy);
int MouseState_IsRight(struct MouseState *self);
int MouseState_IsLeft(struct MouseState *self);
int MouseState_IsTop(struct MouseState *self);
int MouseState_IsBottom(struct MouseState *self);
