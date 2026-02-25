#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

// Abstract Base Class
class SavingsGoal {
protected:
    string goalName;
    double targetAmount;
    double savedAmount;

public:
    SavingsGoal(string name, double target, double saved=0) {
        goalName = name;
        targetAmount = target;
        savedAmount = saved;
    }

    void addDeposit(double amount) {
        if(amount > 0) {
            savedAmount += amount;
            cout << "Deposit added successfully!\n";
        } else {
            cout << "Invalid deposit amount!\n";
        }
    }

    double getProgress() {
        return (savedAmount / targetAmount) * 100;
    }

    string getName() {
        return goalName;
    }

    double getSaved() { return savedAmount; }
    double getTarget() { return targetAmount; }

    virtual void displayStatus() = 0;
    virtual string getType() = 0; // Short or Long term
    virtual ~SavingsGoal() {}
};

// Short Term Goal
class ShortTermGoal : public SavingsGoal {
public:
    ShortTermGoal(string name, double target, double saved=0)
        : SavingsGoal(name, target, saved) {}

    void displayStatus() override {
        cout << "\n[Short Term Goal]\n";
        cout << "Goal: " << goalName << endl;
        cout << "Target Amount: Rs " << targetAmount << endl;
        cout << "Saved Amount: Rs " << savedAmount << endl;
        cout << "Progress: " << getProgress() << "%\n";
    }

    string getType() override { return "Short"; }
};

// Long Term Goal
class LongTermGoal : public SavingsGoal {
public:
    LongTermGoal(string name, double target, double saved=0)
        : SavingsGoal(name, target, saved) {}

    void displayStatus() override {
        cout << "\n[Long Term Goal]\n";
        cout << "Goal: " << goalName << endl;
        cout << "Target Amount: Rs " << targetAmount << endl;
        cout << "Saved Amount: Rs " << savedAmount << endl;
        cout << "Progress: " << getProgress() << "%\n";
    }

    string getType() override { return "Long"; }
};

// Function to save all goals to file
void saveGoals(vector<SavingsGoal*> &goals) {
    ofstream outFile("goals.txt");
    for(auto g : goals) {
        outFile << g->getType() << endl;
        outFile << g->getName() << endl;
        outFile << g->getTarget() << endl;
        outFile << g->getSaved() << endl;
    }
    outFile.close();
}

// Function to load goals from file
void loadGoals(vector<SavingsGoal*> &goals) {
    ifstream inFile("goals.txt");
    if(!inFile) return; // file doesn't exist
    string type, name;
    double target, saved;
    while(inFile >> type) {
        inFile.ignore(); // ignore newline
        getline(inFile, name);
        inFile >> target >> saved;
        inFile.ignore(); // ignore newline
        if(type == "Short") goals.push_back(new ShortTermGoal(name, target, saved));
        else goals.push_back(new LongTermGoal(name, target, saved));
    }
    inFile.close();
}

int main() {
    vector<SavingsGoal*> goals;
    loadGoals(goals); // Load previous goals
    int choice;

    do {
        cout << "\n===== Smart Savings Goal Tracker =====\n";
        cout << "1. Add New Goal\n";
        cout << "2. Add Deposit to Goal\n";
        cout << "3. View All Goals\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if(choice == 1) {
            int type;
            string name;
            double target;

            cout << "1. Short Term Goal\n";
            cout << "2. Long Term Goal\n";
            cout << "Choose goal type: ";
            cin >> type;

            cout << "Enter goal name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter target amount: ";
            cin >> target;

            if(type == 1) goals.push_back(new ShortTermGoal(name, target));
            else goals.push_back(new LongTermGoal(name, target));

            cout << "Goal added successfully!\n";
            saveGoals(goals); // Save after adding
        }

        else if(choice == 2) {
            if(goals.empty()) {
                cout << "No goals available!\n";
                continue;
            }

            for(int i=0; i<goals.size(); i++)
                cout << i+1 << ". " << goals[i]->getName() << endl;

            int index;
            double amount;
            cout << "Select goal number: ";
            cin >> index;

            if(index > 0 && index <= goals.size()) {
                cout << "Enter deposit amount: ";
                cin >> amount;
                goals[index-1]->addDeposit(amount);
                saveGoals(goals); // Save after deposit
            } else {
                cout << "Invalid selection!\n";
            }
        }

        else if(choice == 3) {
            if(goals.empty()) cout << "No goals created yet.\n";
            else for(auto g : goals) g->displayStatus();
        }

    } while(choice != 4);

    // Free memory
    for(auto g : goals) delete g;

    cout << "Thank you for using Smart Savings Goal Tracker!\n";
    return 0;
}