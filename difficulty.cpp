#include "difficulty.h"
#include <algorithm>

// ---------------- Difficulty ----------------
Difficulty::Difficulty(float base, float accel) : base_speed(base), acceleration(accel) {}

float Difficulty::speed_at(float seconds) const
{
    return base_speed + acceleration * seconds;
}

float Difficulty::max_speed() const { return 0.f; }

float Difficulty::step_interval(float seconds) const
{
    return 1.f / speed_at(seconds); // virtual：子類別的速度規則會在這裡生效
}

float Difficulty::get_base_speed() const { return base_speed; }
float Difficulty::get_acceleration() const { return acceleration; }

// ---------------- CappedDifficulty ----------------
CappedDifficulty::CappedDifficulty(float base, float accel, float cap)
    : Difficulty(base, accel), speed_cap(cap) {}

float CappedDifficulty::speed_at(float seconds) const
{
    return std::min(Difficulty::speed_at(seconds), speed_cap);
}

float CappedDifficulty::max_speed() const { return speed_cap; }

// ---------------- 四種難度 ----------------
//                                      起始  加速度  上限
EasyDifficulty::EasyDifficulty()     : CappedDifficulty(5.f, 0.05f, 9.f) {}
NormalDifficulty::NormalDifficulty() : CappedDifficulty(7.f, 0.08f, 13.f) {}
HardDifficulty::HardDifficulty()     : CappedDifficulty(10.f, 0.12f, 18.f) {}
ImpossibleDifficulty::ImpossibleDifficulty() : Difficulty(14.f, 0.20f) {}

std::string EasyDifficulty::name() const { return "Easy"; }
std::string NormalDifficulty::name() const { return "Normal"; }
std::string HardDifficulty::name() const { return "Hard"; }
std::string ImpossibleDifficulty::name() const { return "Impossible"; }

sf::Color EasyDifficulty::color() const { return sf::Color(90, 200, 120); }
sf::Color NormalDifficulty::color() const { return sf::Color(90, 160, 230); }
sf::Color HardDifficulty::color() const { return sf::Color(240, 160, 60); }
sf::Color ImpossibleDifficulty::color() const { return sf::Color(220, 60, 90); }

std::vector<std::unique_ptr<Difficulty>> make_all_difficulties()
{
    std::vector<std::unique_ptr<Difficulty>> list;
    list.push_back(std::make_unique<EasyDifficulty>());
    list.push_back(std::make_unique<NormalDifficulty>());
    list.push_back(std::make_unique<HardDifficulty>());
    list.push_back(std::make_unique<ImpossibleDifficulty>());
    return list;
}
