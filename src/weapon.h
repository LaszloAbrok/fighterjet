#pragma once

#include "gameobject.h"
#include <functional>
#include <string>

using Weapon = std::function<void(Vector2 starting_point, Creator const& create)>;

Weapon makeWeapon(std::string const& name);
