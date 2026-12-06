#pragma once
#include "config.h"
#include "raylib.h"
#include  <functional>
#include <string>

// Strategy pattern with lambdas
// The behavior is a selectable function based on the name
using Behavior = std::function<Vector2(float f)>;

Behavior makeBehavior(std::string const& name);
