#include <fstream>
#include <iostream>
#include <limits>
#include <string>

const int MAX_MATCHES = 20;
const char* MATCHES_FILE = "matches.txt";

class Match {
public:
    std::string team_a;
    int runs_a;
    std::string team_b;
    int runs_b;

    Match() : team_a(""), runs_a(0), team_b(""), runs_b(0) {}

    Match(const std::string& a, int ra, const std::string& b, int rb)
        : team_a(a), runs_a(ra), team_b(b), runs_b(rb) {}

    void printResult() const {
        if (runs_a > runs_b) {
            std::cout << team_a << " " << runs_a << " beat "
                      << team_b << " " << runs_b << '\n';
        } else if (runs_b > runs_a) {
            std::cout << team_b << " " << runs_b << " beat "
                      << team_a << " " << runs_a << '\n';
        } else {
            std::cout << team_a << " " << runs_a << " tied "
                      << team_b << " " << runs_b << '\n';
        }
    }
};

void writeSampleMatches(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not open " << filename << " for writing.\n";
        return;
    }

    const Match sampleMatches[] = {
        Match("Ironclaws", 182, "Tidebreakers", 175),
        Match("Sunforged", 154, "Frostbite", 154),
        Match("Stormcrest", 203, "Cinderfox", 198),
        Match("Bramblekicks", 141, "Stonegate", 149),
        Match("Starweavers", 178, "Mossbacks", 172),
        Match("Cloudrunners", 150, "Ashwood", 155)
    };

    for (const Match& m : sampleMatches) {
        file << m.team_a << ' ' << m.runs_a << ' '
             << m.team_b << ' ' << m.runs_b << '\n';
    }

    std::cout << "Sample matches written to " << filename << ".\n";
}

int loadMatches(const std::string& filename, Match matches[], int maxCount) {
    std::ifstream file(filename);
    if (!file) {
        std::cout << "No matches saved yet\n";
        return -1;
    }

    std::string a;
    std::string b;
    int ra = 0;
    int rb = 0;
    int count = 0;

    while (count < maxCount && (file >> a >> ra >> b >> rb)) {
        matches[count] = Match(a, ra, b, rb);
        ++count;
    }

    return count;
}

void showScorecard(const std::string& filename) {
    Match matches[MAX_MATCHES];
    int count = loadMatches(filename, matches, MAX_MATCHES);
    if (count < 0) {
        return;
    }

    if (count == 0) {
        std::cout << "No matches saved yet\n";
        return;
    }

    std::cout << "\n--- Scorecard (" << count << " matches) ---\n";
    for (int i = 0; i < count; ++i) {
        matches[i].printResult();
    }
}

void appendMatch(const std::string& filename) {
    std::string team_a;
    std::string team_b;
    int runs_a = 0;
    int runs_b = 0;

    std::cout << "Enter team A name (one word): ";
    if (!(std::cin >> team_a)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
        return;
    }

    std::cout << "Enter team A runs: ";
    if (!(std::cin >> runs_a)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
        return;
    }

    std::cout << "Enter team B name (one word): ";
    if (!(std::cin >> team_b)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
        return;
    }

    std::cout << "Enter team B runs: ";
    if (!(std::cin >> runs_b)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
        return;
    }

    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        std::cout << "Could not open " << filename << " for appending.\n";
        return;
    }

    file << team_a << ' ' << runs_a << ' '
         << team_b << ' ' << runs_b << '\n';

    std::cout << "Match added to " << filename << ".\n";
}

void showHighestScore(const std::string& filename) {
    Match matches[MAX_MATCHES];
    int count = loadMatches(filename, matches, MAX_MATCHES);
    if (count < 0) {
        return;
    }

    if (count == 0) {
        std::cout << "No matches saved yet\n";
        return;
    }

    std::string topTeam = matches[0].team_a;
    int topRuns = matches[0].runs_a;

    for (int i = 0; i < count; ++i) {
        if (matches[i].runs_a > topRuns) {
            topRuns = matches[i].runs_a;
            topTeam = matches[i].team_a;
        }
        if (matches[i].runs_b > topRuns) {
            topRuns = matches[i].runs_b;
            topTeam = matches[i].team_b;
        }
    }

    std::cout << "Highest score: " << topTeam << " " << topRuns << '\n';
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--init") {
        writeSampleMatches(MATCHES_FILE);
        return 0;
    }

    int choice = 0;
    while (true) {
        std::cout << "\n1 Show scorecard\n"
                  << "2 Add match\n"
                  << "3 Highest score\n"
                  << "4 Exit\n"
                  << "Choose an option: ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid option. Please enter 1 to 4.\n";
            continue;
        }

        if (choice == 1) {
            showScorecard(MATCHES_FILE);
        } else if (choice == 2) {
            appendMatch(MATCHES_FILE);
        } else if (choice == 3) {
            showHighestScore(MATCHES_FILE);
        } else if (choice == 4) {
            std::cout << "Exiting.\n";
            break;
        } else {
            std::cout << "Invalid option. Please enter 1 to 4.\n";
        }
    }

    return 0;
}
