#ifndef DIFFICULTY_H
#define DIFFICULTY_H

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// 難度系統
//
//   Difficulty (抽象基底類別)          速度 = 起始速度 + 加速度 × 遊玩秒數
//    ├── CappedDifficulty (有上限)     覆寫 speed_at()：速度不超過 max_speed
//    │     ├── EasyDifficulty
//    │     ├── NormalDifficulty
//    │     └── HardDifficulty
//    └── ImpossibleDifficulty          沿用基底公式 → 沒有速度上限
//
// 封裝：速度參數為 private，只能透過建構子設定、透過成員函式讀取
// 繼承：四種難度共用同一套加速公式，只差在參數與是否有上限
// 多型：Game 只持有 const Difficulty*，呼叫 virtual 函式時自動走到對應的子類別
// ---------------------------------------------------------------------------
class Difficulty
{
public:
    virtual ~Difficulty() = default;

    virtual std::string name() const = 0;
    virtual sf::Color color() const = 0;

    // 遊玩 seconds 秒後的移動速度（格 / 秒）
    virtual float speed_at(float seconds) const;

    // 速度上限；回傳 0 代表沒有上限
    virtual float max_speed() const;

    // 移動一格所需的秒數
    float step_interval(float seconds) const;

    float get_base_speed() const;
    float get_acceleration() const;

protected:
    Difficulty(float base_speed, float acceleration);

private:
    float base_speed;   // 起始速度（格 / 秒）
    float acceleration; // 每秒增加的速度（格 / 秒²）
};

// 有速度上限的難度
class CappedDifficulty : public Difficulty
{
public:
    float speed_at(float seconds) const override;
    float max_speed() const override;

protected:
    CappedDifficulty(float base_speed, float acceleration, float max_speed);

private:
    float speed_cap;
};

class EasyDifficulty : public CappedDifficulty
{
public:
    EasyDifficulty();
    std::string name() const override;
    sf::Color color() const override;
};

class NormalDifficulty : public CappedDifficulty
{
public:
    NormalDifficulty();
    std::string name() const override;
    sf::Color color() const override;
};

class HardDifficulty : public CappedDifficulty
{
public:
    HardDifficulty();
    std::string name() const override;
    sf::Color color() const override;
};

// 不繼承 CappedDifficulty：速度會無限制地成長
class ImpossibleDifficulty : public Difficulty
{
public:
    ImpossibleDifficulty();
    std::string name() const override;
    sf::Color color() const override;
};

// 依序建立 Easy、Normal、Hard、Impossible
std::vector<std::unique_ptr<Difficulty>> make_all_difficulties();

#endif
