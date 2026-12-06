#include "behaviour.h"
#include <map>
#include <cmath>
#include <stdexcept>
#include "raymath.h"

using Behavior = std::function<Vector2(float f)>;

Behavior makeBehavior(std::string const& name){

    static const std::map<std::string, Behavior> behaviors = {
        {"straight",
            [](float){
                return Vector2{0.0f, cfg::enemy_speed};
            }
        },
        {"dive",
            [](float t){
                return Vector2{0.0f, cfg::enemy_speed + cfg::dive_accel * t};
            }
        },
        {"sin",
            [](float t){
                return Vector2{cfg::zigzag_amplitude * std::sin(cfg::zigzag_freq*t), cfg::enemy_speed};
            }
        }
    };

    auto it = behaviors.find(name);
    if(it==behaviors.end()){
        throw std::runtime_error("Behavior is not knowsn: " + name);
    }
    return it->second;
}