#ifndef ADVANTAGE_MATRIX_CPP
#define ADVANTAGE_MATRIX_CPP

#include "Platoon.cpp"
#include <algorithm>
using namespace std;

class AdvantageMatrix {
private:
    map<SoldierType, vector<SoldierType>> rules;

public:
    AdvantageMatrix() {
        rules[SoldierType::Militia]       = {SoldierType::Spearmen, SoldierType::LightCavalry};
        rules[SoldierType::Spearmen]      = {SoldierType::LightCavalry, SoldierType::HeavyCavalry};
        rules[SoldierType::LightCavalry]  = {SoldierType::FootArcher, SoldierType::CavalryArcher};
        rules[SoldierType::HeavyCavalry]  = {SoldierType::Militia, SoldierType::FootArcher, SoldierType::LightCavalry};
        rules[SoldierType::CavalryArcher] = {SoldierType::Spearmen, SoldierType::HeavyCavalry};
        rules[SoldierType::FootArcher]    = {SoldierType::Militia, SoldierType::CavalryArcher};
    }

    bool has_advantage(const Platoon& attacker, const Platoon& defender) const {
        auto it = rules.find(attacker.get_type());
        if (it != rules.end()) {
            const auto& advantages = it->second;
            return find(advantages.begin(), advantages.end(), defender.get_type()) != advantages.end();
        }
        return false;
    }
};

#endif