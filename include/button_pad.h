#pragma once
#include "controller.h"
#include "result.h"

enum Result button_pad(struct Controller *controller,
                       enum RelativeType relative_type);
