// 12611227_CAP455_CA4_ProblemSetManager.cpp
// Coding Contest Problem Set Manager - CA4 Integrate and Defend
// Compatible with the CA3 fixed-size binary record (104 bytes).
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <list>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

const string DATA_FILE = "12611227_CAP455_CA3_ProblemSetManager.dat";
const string BACKUP_FILE = "12611227_CAP455_CA4_Backup.dat";
const string CSV_FILE = "12611227_CAP455_CA4_Export.csv";

class ProjectException : public runtime_error {
public:
    explicit ProjectException(const string& message) : runtime_error(message) {}
};

struct ProblemRecord {
    int id;
    char title[51];
    char topic[31];
    char difficulty[7];
    int points;
    int timeLimit;
};
static_assert(sizeof(ProblemRecord) == 104,
              "Record layout must remain 104 bytes for CA3 compatibility");

class PracticeProblem;
class ChallengeProblem;

class Problem {
protected:
    int id;
    string title, topic, difficulty;
    int points, timeLimit;
public:
    Problem() : id(0), points(0), timeLimit(0) {}
    Problem(int i, const string& t, const string& tp, const string& d, int p, int tm)
        : id(i), title(t), topic(tp), difficulty(d), points(p), timeLimit(tm) {}
    virtual ~Problem() {}
    int getId() const { return id; }
    string getDifficulty() const { return difficulty; }
    int getPoints() const { return points; }
    virtual string typeName() const { return "General"; }
    virtual string studyNote() const { return "Review the problem requirements."; }

    void validate() const {
        if (id < 1 || id > 9999) throw ProjectException("ID must be from 1 to 9999.");
        if (title.empty() || title.size() > 50) throw ProjectException("Title must contain 1 to 50 characters.");
        if (topic.empty() || topic.size() > 30) throw ProjectException("Topic must contain 1 to 30 characters.");
        if (difficulty != "Easy" && difficulty != "Medium" && difficulty != "Hard")
            throw ProjectException("Difficulty must be Easy, Medium or Hard.");
        if (points < 10 || points > 1000) throw ProjectException("Points must be from 10 to 1000.");
        if (timeLimit < 1 || timeLimit > 10) throw ProjectException("Time limit must be from 1 to 10 seconds.");
    }

    ProblemRecord toRecord() const {
        validate();
        ProblemRecord r{};
        r.id = id;
        strncpy(r.title, title.c_str(), 50);
        strncpy(r.topic, topic.c_str(), 30);
        strncpy(r.difficulty, difficulty.c_str(), 6);
        r.points = points;
        r.timeLimit = timeLimit;
        return r;
    }

    static unique_ptr<Problem> fromRecord(const ProblemRecord& r);

    friend ostream& operator<<(ostream& out, const Problem& p) {
        out << "ID: " << p.id << "\nTitle: " << p.title << "\nTopic: " << p.topic
            << "\nDifficulty: " << p.difficulty << "\nPoints: " << p.points
            << "\nTime limit: " << p.timeLimit << " seconds"
            << "\nType: " << p.typeName() << "\nStudy note: " << p.studyNote();
        return out;
    }
    friend istream& operator>>(istream& in, Problem& p) {
        in >> p.id;
        in.ignore();
        getline(in, p.title);
        getline(in, p.topic);
        getline(in, p.difficulty);
        in >> p.points >> p.timeLimit;
        return in;
    }
    bool operator==(const Problem& other) const { return id == other.id; }
    bool operator<(const Problem& other) const { return id < other.id; }
};

class PracticeProblem : public Problem {
public:
    using Problem::Problem;
    string typeName() const override { return "Practice Problem"; }
    string studyNote() const override { return "Focus on the concept and a clear solution."; }
};
class ChallengeProblem : public Problem {
public:
    using Problem::Problem;
    string typeName() const override { return "Challenge Problem"; }
    string studyNote() const override { return "Check time complexity and edge cases."; }
};


unique_ptr<Problem> Problem::fromRecord(const ProblemRecord& r) {
    string d(r.difficulty);
    string t(r.title), tp(r.topic);
    if (d == "Hard")
        return unique_ptr<Problem>(new ChallengeProblem(r.id, t, tp, d, r.points, r.timeLimit));
    return unique_ptr<Problem>(new PracticeProblem(r.id, t, tp, d, r.points, r.timeLimit));
}

// Class template: keeps a reusable collection and provides a count.
template <typename T>
class ItemCollection {
    vector<T> items;
public:
    void add(const T& item) { items.push_back(item); }
    size_t size() const { return items.size(); }
    const vector<T>& getItems() const { return items; }
};

// Function template: reusable count for any predicate-compatible collection.
template <typename Container, typename Predicate>
int countMatching(const Container& items, Predicate condition) {
    return static_cast<int>(count_if(items.begin(), items.end(), condition));
}

string readLine(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}
int readInt(const string& prompt) {
    string line = readLine(prompt);
    stringstream ss(line);
    int value;
    char extra;
    if (!(ss >> value) || (ss >> extra))
        throw ProjectException("Please enter a valid whole number.");
    return value;
}
string readRequiredText(const string& prompt, size_t maxLength) {
    string value = readLine(prompt);
    if (value.empty() || value.size() > maxLength)
        throw ProjectException("Text cannot be blank and must not exceed " + to_string(maxLength) + " characters.");
    return value;
}
string readDifficulty() {
    string d = readLine("Difficulty (Easy/Medium/Hard): ");
    if (d != "Easy" && d != "Medium" && d != "Hard")
        throw ProjectException("Choose Easy, Medium or Hard.");
    return d;
}
unique_ptr<Problem> inputProblem(int fixedId = -1) {
    int id = fixedId == -1 ? readInt("Problem ID (1-9999): ") : fixedId;
    string title = readRequiredText("Title (max 50): ", 50);
    string topic = readRequiredText("Topic (max 30): ", 30);
    string difficulty = readDifficulty();
    int points = readInt("Points (10-1000): ");
    int time = readInt("Time limit in seconds (1-10): ");
    unique_ptr<Problem> p;
    if (difficulty == "Hard")
        p.reset(new ChallengeProblem(id, title, topic, difficulty, points, time));
    else
        p.reset(new PracticeProblem(id, title, topic, difficulty, points, time));
    p->validate();
    return p;
}

class ProblemManager {
    vector<unique_ptr<Problem> > problems;

    int findIndex(int id) const {
        for (size_t i = 0; i < problems.size(); ++i)
            if (problems[i]->getId() == id) return static_cast<int>(i);
        return -1;
    }
    void saveAll(const vector<unique_ptr<Problem> >& items) const {
        string temp = DATA_FILE + ".tmp";
        ofstream out(temp.c_str(), ios::binary | ios::trunc);
        if (!out) throw ProjectException("Cannot create temporary data file.");
        for (const auto& p : items) {
            ProblemRecord r = p->toRecord();
            out.write(reinterpret_cast<const char*>(&r), sizeof(r));
            if (!out) throw ProjectException("Could not write all records.");
        }
        out.close();
        if (!out) throw ProjectException("Could not close temporary data file.");
        remove(BACKUP_FILE.c_str());
        ifstream check(DATA_FILE.c_str(), ios::binary);
        if (check.good()) {
            check.close();
            if (rename(DATA_FILE.c_str(), BACKUP_FILE.c_str()) != 0)
                throw ProjectException("Could not preserve the previous data file.");
        }
        if (rename(temp.c_str(), DATA_FILE.c_str()) != 0) {
            rename(BACKUP_FILE.c_str(), DATA_FILE.c_str());
            throw ProjectException("Could not replace the data file; previous data was restored.");
        }
    }
public:
    ProblemManager() { load(); }
    void load() {
        problems.clear();
        ifstream in(DATA_FILE.c_str(), ios::binary);
        if (!in) return; // First run: an empty file will be created on first save.
        ProblemRecord r;
        while (in.read(reinterpret_cast<char*>(&r), sizeof(r))) {
            unique_ptr<Problem> p = Problem::fromRecord(r);
            p->validate();
            problems.push_back(move(p));
        }
        if (!in.eof()) throw ProjectException("Data file could not be read completely.");
        if (in.gcount() != 0) throw ProjectException("Data file has an incomplete record.");
    }
    void add() {
        unique_ptr<Problem> p = inputProblem();
        if (findIndex(p->getId()) != -1) throw ProjectException("That ID already exists.");
        problems.push_back(move(p));
        saveAll(problems);
        cout << "Problem added and saved.\n";
    }
    void viewAll() {
        if (problems.empty()) { cout << "No problems available.\n"; return; }
        sort(problems.begin(), problems.end(),
             [](const unique_ptr<Problem>& a, const unique_ptr<Problem>& b) { return *a < *b; });
        for (const auto& p : problems) {
            cout << "\n-----------------------------\n" << *p << "\n";
        }
        int hardCount = countMatching(problems, [](const unique_ptr<Problem>& p) {
            return p->getDifficulty() == "Hard";
        });
        cout << "\nTotal: " << problems.size() << " | Hard problems: " << hardCount << "\n";
    }
    void search() const {
        int id = readInt("Enter ID to search: ");
        auto it = find_if(problems.begin(), problems.end(), [id](const unique_ptr<Problem>& p) {
            return p->getId() == id;
        });
        if (it == problems.end()) cout << "Problem not found.\n";
        else cout << "\n" << **it << "\n";
    }
    void update() {
        int id = readInt("Enter ID to update: ");
        int index = findIndex(id);
        if (index == -1) { cout << "Problem not found.\n"; return; }
        cout << "\nCurrent record:\n" << *problems[index] << "\n";
        if (readLine("Update this record? (Y/N): ") != "Y") { cout << "Update cancelled.\n"; return; }
        unique_ptr<Problem> replacement = inputProblem(id);
        replacement->validate();
        problems[index] = move(replacement);
        saveAll(problems);
        cout << "Problem updated and saved. ID remains unchanged.\n";
    }
    void removeProblem() {
        int id = readInt("Enter ID to delete: ");
        int index = findIndex(id);
        if (index == -1) { cout << "Problem not found.\n"; return; }
        cout << "\nSelected record:\n" << *problems[index] << "\n";
        if (readLine("Delete this record? (Y/N): ") != "Y") { cout << "Delete cancelled.\n"; return; }
        vector<unique_ptr<Problem> > remaining;
        for (size_t i = 0; i < problems.size(); ++i)
            if (static_cast<int>(i) != index)
                remaining.push_back(Problem::fromRecord(problems[i]->toRecord()));
        saveAll(remaining);
        problems.swap(remaining);
        cout << "Problem deleted. Backup retained as " << BACKUP_FILE << "\n";
    }
    void exportCSV() const {
        ofstream out(CSV_FILE.c_str());
        if (!out) throw ProjectException("Could not create CSV file.");
        out << "ID,Title,Topic,Difficulty,Points,TimeLimitSeconds\n";
        for (const auto& p : problems) {
            ProblemRecord r = p->toRecord();
            out << r.id << ",\"" << r.title << "\",\"" << r.topic << "\","
                << r.difficulty << "," << r.points << "," << r.timeLimit << "\n";
        }
        if (!out) throw ProjectException("CSV export failed.");
        cout << "CSV exported to " << CSV_FILE << "\n";
    }
    void showSummary() const {
        ItemCollection<int> idCollection;
        list<string> difficultyList;
        for (const auto& p : problems) {
            idCollection.add(p->getId());
            difficultyList.push_back(p->getDifficulty());
        }
        int hardCount = count_if(difficultyList.begin(), difficultyList.end(),
            [](const string& d) { return d == "Hard"; });
        cout << "Records: " << idCollection.size() << "\n"
             << "Easy/Medium: " << (static_cast<int>(problems.size()) - hardCount) << "\n"
             << "Hard: " << hardCount << "\n";
    }
};

int main() {
    try {
        ProblemManager manager;
        while (true) {
            cout << "\n===== CODING CONTEST PROBLEM SET MANAGER (CA4) =====\n"
                 << "1. Add Problem\n2. View All Problems\n3. Search by ID\n"
                 << "4. Update Problem\n5. Delete Problem\n6. Export CSV\n"
                 << "7. Show Summary\n0. Exit\n";
            try {
                int choice = readInt("Enter choice: ");
                switch (choice) {
                    case 1: manager.add(); break;
                    case 2: manager.viewAll(); break;
                    case 3: manager.search(); break;
                    case 4: manager.update(); break;
                    case 5: manager.removeProblem(); break;
                    case 6: manager.exportCSV(); break;
                    case 7: manager.showSummary(); break;
                    case 0: cout << "Thank you. Data is saved.\n"; return 0;
                    default: cout << "Invalid choice. Select 0 to 7.\n";
                }
            } catch (const ProjectException& e) {
                cout << "Input/operation error: " << e.what() << "\n";
            }
        }
    } catch (const exception& e) {
        cerr << "Application could not start: " << e.what() << "\n";
        return 1;
    }
}
