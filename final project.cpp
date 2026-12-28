#include <cctype>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

const int maxActivities = 100;
const int MaxUsers = 100;
const string TheFile = "Fitness Tracker.txt";
int UsersNumber = 0;

// Reads a number and asks again if the input is not a number.
// If the input has ended, the value is set to 0 (Logout / Exit in the menus).
template <typename T>
void readNumber(string prompt, T& value) {
    cout << prompt;
    while (!(cin >> value)) {
        if (cin.eof()) {
            value = 0;
            return;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Please enter a number: ";
    }
    cin.ignore(10000, '\n');
}

// Reads a full line, so the text can contain spaces.
void readText(string prompt, string& text) {
    cout << prompt;
    getline(cin >> ws, text);
    while (!text.empty() && isspace((unsigned char)text.back())) {
        text.pop_back();
    }
}

struct FitnessGoal {
    float targetWeight;
    float targetDistance;
    int targetDuration;
};

struct Activity {
    string type;
    float duration;
    float distance;
    float caloriesBurned;
    int intensity;
};

class User {
public:
    string name;
    int age;
    float weight;
    float height;
    FitnessGoal goal = {0, 0, 0};
    Activity activities[maxActivities];
    int activityCount = 0;
    int goalsCount = 0;
    User() {}

    User(string n) {
        name = n;
        activityCount = 0;
        goalsCount = 0;
    }

    void logActivity()
    {
        if (activityCount >= maxActivities)
        {
            cout << "Activity log is full!\n";
            return;
        }
        else {
            Activity& a = activities[activityCount];
            readText("Enter Activity Type (e.g., Running, Walking): ", a.type);
            readNumber("Enter Duration (minutes): ", a.duration);
            readNumber("Enter Distance (km): ", a.distance);
            readNumber("Enter Calories Burned: ", a.caloriesBurned);
            readNumber("Enter Intensity (1-10): ", a.intensity);
            if (!cin) return; // input ended before the activity was complete

            activityCount++;
            cout << "Activity logged successfully!\n";
        }
    }

    void setFitnessGoal() {
        FitnessGoal newGoal;
        readNumber("Enter Target Weight (kg): ", newGoal.targetWeight);
        readNumber("Enter Target Distance (km): ", newGoal.targetDistance);
        readNumber("Enter Target Duration (minutes): ", newGoal.targetDuration);
        if (!cin) return; // input ended before the goal was complete

        goal = newGoal;
        cout << "Goals updated successfully!\n";
        goalsCount++;
    }

    void viewActivities()
    {
        if (activityCount == 0)
        {
            cout << "No activities logged yet.\n";
            return;
        }
        else {

            cout << "\n--- Logged Activities ---\n";
            for (int i = 0; i < activityCount; i++) {
                cout << i + 1 << ". Type: " << activities[i].type
                    << ", Duration: " << activities[i].duration << " min"
                    << ", Distance: " << activities[i].distance << " km"
                    << ", Calories: " << activities[i].caloriesBurned
                    << ", Intensity: " << activities[i].intensity << "\n \n";
            }
        }
    }

    void viewFitnessGoal()
    {
        if (goalsCount == 0)
        {
            cout << "No Goals logged yet.\n";
            return;
        }
        else {
            cout << "\n--- Your Fitness Goals ---\n";
            cout << "Target Weight: " << goal.targetWeight << " kg\n";
            cout << "Target Distance: " << goal.targetDistance << " km\n";
            cout << "Target Duration: " << goal.targetDuration << " minutes\n";
        }

    }

    void menuLoop() {
        int choice;
        do {
            cout << "\n===== Fitness Tracker Menu =====\n";
            cout << "1. Log Activity\n";
            cout << "2. Set Fitness Goal\n";
            cout << "3. View Activities\n";
            cout << "4. View Fitness Goals\n";
            cout << "0. Logout\n";
            readNumber("Select an option: ", choice);

            switch (choice) {
            case 1:
                logActivity();
                break;
            case 2:
                setFitnessGoal();
                break;
            case 3:
                viewActivities();
                break;
            case 4:
                viewFitnessGoal();
                break;
            case 0:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid option.\n";
                break;
            }
        } while (choice != 0);
    }
};

User users[MaxUsers];

void signup() {
    if (UsersNumber >= MaxUsers) {
        cout << "User limit reached. No more profiles can be created.\n";
        return;
    }

    string name;
    bool found;

    do {
        found = false;
        readText("Enter your name: ", name);
        for (int i = 0; i < UsersNumber; i++) {
            if (users[i].name == name) {
                found = true;
                cout << name << " is taken.\n";
                break;
            }
        }
    } while (found == true);

    User new_user(name);
    readNumber("Enter age: ", new_user.age);
    readNumber("Enter weight (kg): ", new_user.weight);
    readNumber("Enter height (cm): ", new_user.height);
    if (!cin) return; // input ended before the profile was complete

    users[UsersNumber++] = new_user;
    cout << "Profile created successfully!\n";
}

void login() {
    string name;
    readText("Enter your name: ", name);

    for (int i = 0; i < UsersNumber; i++) {
        if (users[i].name == name) {
            users[i].menuLoop();
            return;
        }
    }

    cout << "User not found.\n";
}

void loadFromFile(string filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "No previous data found.\n";
        return;
    }

    while (file && UsersNumber < MaxUsers) {
        User user;
        getline(file >> ws, user.name);
        if (user.name.empty()) break;

        file >> user.age >> user.weight >> user.height;
        file >> user.goal.targetWeight >> user.goal.targetDistance >> user.goal.targetDuration;

        // A user without a goal is saved as "0 0 0". The small limit also skips
        // the near-zero junk values that older versions could save.
        if (user.goal.targetWeight > 0.001 || user.goal.targetDistance > 0.001 || user.goal.targetDuration > 0) {
            user.goalsCount = 1;
        }

        file >> user.activityCount;
        for (int i = 0; i < user.activityCount; i++) {
            // The last four values are numbers. Everything before them is the type.
            string line;
            getline(file >> ws, line);
            size_t split = line.size();
            for (int k = 0; k < 4 && split != string::npos && split > 0; k++) {
                split = line.rfind(' ', split - 1);
            }
            if (split == string::npos) split = 0;

            user.activities[i].type = line.substr(0, split);
            stringstream numbers(line.substr(split));
            numbers >> user.activities[i].duration
                >> user.activities[i].distance
                >> user.activities[i].caloriesBurned
                >> user.activities[i].intensity;
        }

        users[UsersNumber++] = user;
    }

    file.close();
}

void saveToFile(string filename) {
    ofstream file(filename);

    for (int i = 0; i < UsersNumber; i++) {
        file << users[i].name << "\n";
        file << users[i].age << " " << users[i].weight << " " << users[i].height << "\n";
        file << users[i].goal.targetWeight << " " << users[i].goal.targetDistance << " " << users[i].goal.targetDuration << "\n";
        file << users[i].activityCount << "\n";

        for (int j = 0; j < users[i].activityCount; j++) {
            file << users[i].activities[j].type << " "
                << users[i].activities[j].duration << " "
                << users[i].activities[j].distance << " "
                << users[i].activities[j].caloriesBurned << " "
                << users[i].activities[j].intensity << "\n";
        }
    }

    file.close();
}

int main() {
    loadFromFile(TheFile);
    int choice;
    do {
        cout << "\n===== Fitness Tracker =====\n";
        cout << "1. Create New Profile (sign up)\n";
        cout << "2. Load Your Profile (login)\n";
        cout << "0. Save & Exit\n";
        readNumber("Select an option: ", choice);

        switch (choice) {
        case 1:
            signup();
            break;
        case 2:
            login();
            break;
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid option.\n";
            break;
        }

        saveToFile(TheFile);
    } while (choice != 0);
}
