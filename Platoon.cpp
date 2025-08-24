
#ifndef PLATOON_CPP
#define PLATOON_CPP

#include <string>
#include <vector>
#include <map>
using namespace std;

enum class SoldierType {
    Militia,
    Spearmen,
    LightCavalry,
    HeavyCavalry,
    FootArcher,
    CavalryArcher
};

SoldierType string_to_soldier_type(const string& str) {
    static const map<string, SoldierType> lookup = {
        {"Militia", SoldierType::Militia},
        {"Spearmen", SoldierType::Spearmen},
        {"LightCavalry", SoldierType::LightCavalry},
        {"HeavyCavalry", SoldierType::HeavyCavalry},
        {"FootArcher", SoldierType::FootArcher},
        {"CavalryArcher", SoldierType::CavalryArcher}
    };
    return lookup.at(str);
}

string soldier_type_to_string(SoldierType type) {
    static const map<SoldierType, string> lookup = {
        {SoldierType::Militia, "Militia"},
        {SoldierType::Spearmen, "Spearmen"},
        {SoldierType::LightCavalry, "LightCavalry"},
        {SoldierType::HeavyCavalry, "HeavyCavalry"},
        {SoldierType::FootArcher, "FootArcher"},
        {SoldierType::CavalryArcher, "CavalryArcher"}
    };
    return lookup.at(type);
}

class Platoon {
private:
    SoldierType type;
    int size;

public:
    Platoon(SoldierType p_type, int p_size) : type(p_type), size(p_size) {}

    SoldierType get_type() const { return type; }
    int get_size() const { return size; }

    std::string to_string() const {
        return soldier_type_to_string(type) + "#" + std::to_string(size);
    }
};

#endif