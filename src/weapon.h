#pragma once

#include "gameobject.h"
#include <functional>
#include <string>

// Similar approach as in behavior
// The player simply calls it, it does not know what how the bullted flie
using Weapon = std::function<void(Vector2 starting_point, Creator const& create)>;

Weapon makeWeapon(std::string const& name);
