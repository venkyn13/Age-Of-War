#include <iostream>
#include <sstream>

#include "BattleSimulator.cpp"
using namespace std;

vector<Platoon> parse_platoons(const string& input_line) {
    vector<Platoon> platoons;
    stringstream ss(input_line);
    string platoon_str;

    while (getline(ss, platoon_str, ';')) {
        stringstream platoon_ss(platoon_str);
        string type_str, size_str;

        if (getline(platoon_ss, type_str, '#') && getline(platoon_ss, size_str)) {
            platoons.emplace_back(string_to_soldier_type(type_str), stoi(size_str));
        }
    }
    return platoons;
}

string format_arrangement_output(const vector<Platoon>& arrangement) {
    string result = "";
    for (size_t i = 0; i < arrangement.size(); ++i) {
        result += arrangement[i].to_string();
        if (i < arrangement.size() - 1) {
            result += ";";
        }
    }
    return result;
}


int main() {
    string own_forces_line, opponent_forces_line;

    getline(cin, own_forces_line);
    getline(cin, opponent_forces_line);

    auto own_platoons = parse_platoons(own_forces_line);
    auto opponent_platoons = parse_platoons(opponent_forces_line);

    BattleSimulator simulator(move(own_platoons), opponent_platoons);
    
    auto winning_arrangement = simulator.find_winning_arrangement();

    if (winning_arrangement) {
        cout << format_arrangement_output(*winning_arrangement) << endl;
    } else {
        cout << "There is no chance of winning" << endl;
    }

    return 0;
}