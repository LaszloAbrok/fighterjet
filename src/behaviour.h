#pragma once
#include "config.h"
#include "raylib.h"
#include  <functional>
#include <string>

using Behavior = std::function<Vector2(float f)>;

Behavior makeBehavior(std::string const& name);
