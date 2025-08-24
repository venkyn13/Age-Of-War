#ifndef BATTLE_SIMULATOR_CPP
#define BATTLE_SIMULATOR_CPP

#include "AdvantageMatrix.cpp"
#include <optional>
#include <utility>
#include <algorithm>
using namespace std;

class BattleSimulator {
private:
    vector<Platoon> own_platoons;
    const vector<Platoon>& opponent_platoons;
    AdvantageMatrix advantage_matrix;
    static const int MIN_WINS_FOR_VICTORY = 3;

    bool is_win(const Platoon& own, const Platoon& opponent) const {
        if (advantage_matrix.has_advantage(own, opponent)) {
            return own.get_size() * 2 > opponent.get_size();
        }
        return own.get_size() > opponent.get_size();
    }

    int calculate_wins(const std::vector<Platoon>& arrangement) const {
        int win_count = 0;
        for (size_t i = 0; i < arrangement.size(); ++i) {
            if (is_win(arrangement[i], opponent_platoons[i])) {
                win_count++;
            }
        }
        return win_count;
    }

public:
    BattleSimulator(vector<Platoon> p_own, const vector<Platoon>& p_opponent)
        : own_platoons(move(p_own)), opponent_platoons(p_opponent) {}

    optional<vector<Platoon>> find_winning_arrangement() {
        sort(own_platoons.begin(), own_platoons.end(), [](const Platoon& a, const Platoon& b) {
            return a.to_string() < b.to_string();
        });
        
        do {
            if (calculate_wins(own_platoons) >= MIN_WINS_FOR_VICTORY) {
                return own_platoons;
            }
        } while (next_permutation(own_platoons.begin(), own_platoons.end(), [](const Platoon& a, const Platoon& b) {
            return a.to_string() < b.to_string();
        }));

        return nullopt;
    }
};

#endif