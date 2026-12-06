#include "weapon.h"
#include <map>
#include "config.h"
#include "bullet.h"
#include <stdexcept>

Weapon makeWeapon(std::string const& name){
 
    static const std::map<std::string, Weapon> weapons= {
    {"single",
        [](Vector2 starting_point, Creator const& creator){
            creator(std::make_unique<Bullet>(
                starting_point,
                Vector2{0.0f, -cfg::player_bullet_speed},
                Hostility::Player
            ));
        }
    },
    {"double",
        [](Vector2 starting_point, Creator const& creator){
            creator(std::make_unique<Bullet>(
                (starting_point - Vector2{10, 0}),
                Vector2{0.0f, -cfg::player_bullet_speed},
                Hostility::Player
            ));
            creator(std::make_unique<Bullet>(
                (starting_point - Vector2{-10, 0}),
                Vector2{0.0f, -cfg::player_bullet_speed},
                Hostility::Player
            ));
        }
    },
    {"spread",
        [](Vector2 starting_point, Creator const& creator){
            creator(std::make_unique<Bullet>(
                (starting_point),
                Vector2{0.0f, -cfg::player_bullet_speed},
                Hostility::Player
            ));
            creator(std::make_unique<Bullet>(
                starting_point,
                Vector2{-120.0f, -cfg::player_bullet_speed},
                Hostility::Player
            ));
            creator(std::make_unique<Bullet>(
                starting_point,
                Vector2{120.0f, -cfg::player_bullet_speed},
                Hostility::Player
            ));
        }
    }
    };

    auto it = weapons.find(name);
    if(it==weapons.end()){
        throw std::runtime_error("Behavior is not knowsn: " + name);
    }
    return it->second;


}