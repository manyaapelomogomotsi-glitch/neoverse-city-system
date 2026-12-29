#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <list>
#include <queue>
#include <stack>
#include <algorithm>
#include <string>
#include <ctime>
#include <iomanip>
#include <map>
#include <numeric>
#include <cctype>
using namespace std;

class Engineer {
    string engineerID;
    string username;
    string encryptedPassword;
    string clearanceLevel;


public:
    Engineer() {}
    Engineer(string id, string un, string ep, string cl)
        : engineerID(id), username(un), encryptedPassword(ep), clearanceLevel(cl) {}

    string getID() const { return engineerID; }
    string getUsername() const { return username; }
    string getEncrypted() const { return encryptedPassword; }
    string getClearance() const { return clearanceLevel; }

};

struct SensorReading {
    int id;
    double value;
    string timestamp;
    string message;
};

struct CityLog {
    int id;
    string timestamp;
    string message;
};

struct Event {
    int id;
    string type;
    string description;
    int priority;
    string arrivalTime;
    double responseTime; 
    bool processed;

    Event() : id(0), priority(0), responseTime(0), processed(false) {}
    Event(int i, string t, string d, int p, string a)
        : id(i), type(t), description(d), priority(p), arrivalTime(a), responseTime(0), processed(false) {}
};

struct EmergencyEvent {
    int id;
    string type;
    string description;
    int severity;
    string timestamp;

    EmergencyEvent() : id(0), severity(0) {}
    EmergencyEvent(int i, string t, string d, int s, string ts)
        : id(i), type(t), description(d), severity(s), timestamp(ts) {}
};

class CityComponent {
protected:
    int componentID;
    string name;
    bool active;

public:
    CityComponent(int id, string n) : componentID(id), name(n), active(true) {}
    virtual ~CityComponent() = default;

    void activate() { active = true; cout << name << " activated.\n"; }
    void deactivated() { active = false; cout << name << " deactivated.\n"; }
    string getStatus() const { return name + (active ? " ACTIVE" : " INACTIVE"); }

    virtual void processedEvent(const Event &e) = 0;
};

class PowerSystem : public CityComponent {
    double powerLevel;

public:
    PowerSystem(int id, string n, double p) : CityComponent(id, n), powerLevel(p) {}

    void supplyPower() {
        cout << "Supplying power. Level: " << powerLevel << "%\n";
    }

    void processedEvent(const Event &e) override {
        if (e.type == "Power failure") {
            powerLevel -= 10;
            cout << "[PowerSystem] Power failure handled. Level now " << powerLevel << "%\n";
        } else {
            powerLevel += 5;
            cout << "[PowerSystem] Normal event. Power level " << powerLevel << "%\n";
        }
    }
};

class TransportSystem : public CityComponent {
    int trafficFlow;

public:
    TransportSystem(int id, string n, int tf) : CityComponent(id, n), trafficFlow(tf) {}

    void manageTraffic() {
        cout << "Managing traffic. Flow: " << trafficFlow << "\n";
    }

    void processedEvent(const Event &e) override {
        if (e.type == "Traffic accident") {
            trafficFlow += 20;
            cout << "[TransportSystem] Accident handled. Traffic flow " << trafficFlow << "\n";
        } else {
            trafficFlow -= 10;
            cout << "[TransportSystem] Normal event. Traffic flow " << trafficFlow << "\n";
        }
    }
};

class HealthSystem : public CityComponent {
    int hospitalCnt;

public:
    HealthSystem(int id, string n, int h) : CityComponent(id, n), hospitalCnt(h) {}

    void provideCare() {
        cout << "Providing care. Hospitals available: " << hospitalCnt << "\n";
    }

    void processedEvent(const Event &e) override {
        if (e.type == "Health emergency") {
            hospitalCnt++;
            cout << "[HealthSystem] Health emergency hanlded. Hosptial: " << hospitalCnt << "\n";
        }
    }
 };

 class SecuritySystem : public CityComponent {
    int threatLevel;

public:
    SecuritySystem(int id, string n, int t) : CityComponent(id, n), threatLevel(t) {}

    void monitorCity() {
        cout << "Monitering city. Threat Level: " << threatLevel << "\n";
    }

    void processedEvent(const Event &e) override {
        if (e.type == "Security alert") {
            threatLevel +=5;
            cout << "[SecuritySystem] Security alert handled. Threat level " << threatLevel << "\n";
        }
    }
 };

//Gloabl data
vector<Engineer> engineers;
vector<SensorReading> sensorData;
list<CityLog> cityLogs;
queue<Event> eventQueue;
stack<EmergencyEvent> emergencyStack;
vector<Event> eventHistory;
vector<CityComponent *> components;

int nextLogId = 1;
int nextEventId = 1;
int nextEmergencyId = 1;
int nextSensorId = 1;
int nextSensor = 1;
int totalProcessed = 0;

// encryption
string encryptPassword(const string &password) {
    string encrypted = password;
    for (char &c : encrypted) {
        c += 3;
    }
    return encrypted;
}

// logging 
// return current timestamp as string
string now() {
    time_t t = time(nullptr);
    char buf[64];
    if (strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t)))
        return string(buf);
    return string();
}

void addlog(const string &msg) {
    cityLogs.push_back({nextLogId++, now(), msg});
}

// Compatibility wrapper
void addLog(const string &msg) {
    addlog(msg);
}

//file handling
void loadEngineers() {
    ifstream fin("engineers.dat");
    if (!fin) {
        engineers.emplace_back("ENG001", "admin", encryptPassword("admin123"), "High");
        engineers.emplace_back("ENG002", "tech", encryptPassword("tech123"), "Medium");
        return;
    }
    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string id, user, pass, clear;
        getline(ss, id, '|');
        getline(ss, user, '|');
        getline(ss, pass, '|');
        getline(ss, clear, '|');
        if (!id.empty()) engineers.emplace_back(id, user, pass, clear);
    }
}

void saveEngineers() {
    ofstream fout("engineers.dat");
    for (auto &e : engineers) {
        fout << e.getID() << "|" << e.getUsername() << "|" << e.getEncrypted() << "|" << e.getClearance() << "\n";
    }
}

void loadEvents() {
    ifstream fin("events.dat");
    if (!fin) {
        eventQueue.push(Event(nextEventId++, "Traffic accident", "Main road crash", 4, now()));
        eventQueue.push(Event(nextEventId++, "Power failure", "Grid sector 7", 5, now()));
        eventQueue.push(Event(nextEventId++, "Network overload", "Data centre spike", 3, now()));
        return;
    }

    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string id, type, desc, priority, arrival, resp, proc;
        getline(ss, id, '|');
        getline(ss, type, '|');
        getline(ss, desc, '|');
        getline(ss, priority, '|');
        getline(ss, arrival, '|');
        getline(ss, resp, '|');
        getline(ss, proc, '|');

        if (!id.empty()) {
            Event e(stoi(id), type, desc, stoi(priority), arrival);
            e.responseTime = stod(resp);
            e.processed = (proc == "1");
            eventQueue.push(e);
            nextEventId = max(nextEventId, e.id + 1);
        }
    }
}

void loadEvent() {
    loadEvents();
}

void saveEvents() {
    ofstream fout("events.dat");
    queue<Event> temp = eventQueue;

    while (!temp.empty()) {
        Event e = temp.front();
        temp.pop();
        fout << e.id << "|" << e.type << "|" << e.description << "|" << e.priority << "|"
             << e.arrivalTime << "|" << e.responseTime << "|" << (e.processed ? 1 : 0) << "\n";
    }
}

void loadLogs() {
    ifstream fin("city_logs.dat");
    if (!fin) {
        cityLogs.push_back({nextLogId++, now(), "System initialised."});
        return;
    }

    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        string id, ts, msg;
        getline(ss, id, '|');
        getline(ss, ts, '|');
        getline(ss, msg, '|');
        if (!id.empty()) {
            cityLogs.push_back({stoi(id), ts, msg});
            nextLogId = max(nextLogId, stoi(id) + 1);
        }
    }
}

void saveLogs() {
    ofstream fout("city_logs.dat");
    for (const auto &log : cityLogs) {
        fout << log.id << "|" << log.timestamp << "|" << log.message << "\n";
    }
}

void exportLogsCSV() {
    ofstream fout("city_logs.csv");
    fout << "ID,Timestamp,Message\n";
    for (const auto &log : cityLogs) {
        fout << log.id << "," << log.timestamp << "," << log.message << "\n";
    }
    cout << "Logs exported to city_logs.csv\n";
}

void saveConfig() {
    ofstream fout("config.txt");
    fout << "NeoVerse City Management System Configuration\n";
}

void loadConfig() {
    ifstream fin("config.txt");
    if (!fin) {
        saveConfig();
        return;
    }
    string line;
    getline(fin, line);
    cout << "COnfig loaded: " << line << "\n";
}

//login
bool authenticateEngineer(const string &username, const string &password, bool &logged) {
    string enc = encryptPassword(password);
    auto it = find_if(engineers.begin(), engineers.end(), [&](const Engineer &e) {
        return e.getUsername() == username && e.getEncrypted() == enc;
    });

    if (it != engineers.end()) {
        logged = true;
        return true;
    }

    logged = false;
    return false;
}

bool authenticate(const string &username, const string &password, Engineer &current) {
    bool logged = false;
    if (!authenticateEngineer(username, password, logged)) {
        return false;
    }

    auto it = find_if(engineers.begin(), engineers.end(), [&](const Engineer &e) {
        return e.getUsername() == username;
    });

    if (it != engineers.end()) {
        current = *it;
        return true;
    }

    return false;
}

//menu functions
void viewSensorData() {
    cout << "Sensor Data:\n";
    for (auto &s : sensorData) {
        cout << s.id << " | " << s.timestamp << " | " << s.message << "\n";
    }
}
void addSensorReading() {
    SensorReading s;
    s.id = nextSensorId++;
    cout << "Message: "; cin >> s.message;
    s.timestamp = now();
    sensorData.push_back(s);
    addLog("Sensor reading added: " + s.message);
    cout << "Sensor reading added.\n";
}

void removeSensorReading() {
    int id;
    cout << "Enter sensor ID to remove: "; cin >> id;
    auto it = remove_if(sensorData.begin(), sensorData.end(), [&](const SensorReading &s) {
        return s.id == id;
    });
    if (it != sensorData.end()) {
        sensorData.erase(it, sensorData.end());
        addLog("Sensor reading removed: " + to_string(id));
        cout << "Removed.\n";
    } else {
        cout << "Not found.\n";
    }
}

void sortAndAnalyseSensors() {
    if (sensorData.empty()) {
        cout << "No sensor data.\n";
        return;
    }
    sort(sensorData.begin(), sensorData.end(), [](const SensorReading &a, const SensorReading &b) {
        return a.value < b.value;
    });
    auto minIt = min_element(sensorData.begin(), sensorData.end(), [](const SensorReading &a, const SensorReading &b) {
        return a.value < b.value;
    });
    auto maxIt = max_element(sensorData.begin(), sensorData.end(), [](const SensorReading &a, const SensorReading &b) {
        return a.value < b.value;
    });
    int critical = count_if(sensorData.begin(), sensorData.end(), [](const SensorReading &s) {
        return s.value > 90;
    });
    cout << "Sorted. Min: " << minIt->value << ", Max: " << maxIt->value
         << ", Critical readings: " << critical << "\n";
}

void addEvent() {
    Event e;
    e.id = nextEventId++;
    cout << "Event type: "; cin >> e.type;
    cin.ignore();
    cout << "Description: "; getline(cin, e.description);
    cout << "Priority (1-5): "; cin >> e.priority;
    e.arrivalTime = now();
    eventQueue.push(e);
    addLog("Event added: " + e.type);
    cout << "Event queued.\n";
}

void processEvent() {
    if (eventQueue.empty()) {
        cout << "No events in queue.\n";
        return;
    }
    Event e = eventQueue.front();
    eventQueue.pop();
    e.processed = true;
    e.responseTime = (rand() % 5) + 1;
    totalProcessed++;
    eventHistory.push_back(e);

    cout << "\nProcessing event " << e.id << ": " << e.type << " - " << e.description << "\n";
    for (auto comp : components) {
        comp->processedEvent(e);
    }
    addLog("Processed event: " + e.type);
}

void addEmergency() {
    EmergencyEvent ee;
    ee.id = nextEmergencyId++;
    cout << "Emergency type: "; cin >> ee.type;
    cin.ignore();
    cout << "Description: "; getline(cin, ee.description);
    cout << "Severity (1-10): "; cin >> ee.severity;
    ee.timestamp = now();
    emergencyStack.push(ee);
    addLog("Emergency added: " + ee.type);
    cout << "Emergency pushed to stack.\n";
}

void resolveEmergency() {
    if (emergencyStack.empty()) {
        cout << "No emergencies.\n";
        return;
    }
    EmergencyEvent ee = emergencyStack.top();
    emergencyStack.pop();
    cout << "Resolving emergency: " << ee.type << " - " << ee.description
         << " (severity " << ee.severity << ")\n";
    addLog("Resolved emergency: " + ee.type);
}

void searchEvent() {
    int id;
    cout << "Enter event ID to search: "; cin >> id;
    queue<Event> temp = eventQueue;
    bool found = false;
    while (!temp.empty()) {
        Event e = temp.front();
        temp.pop();
        if (e.id == id) {
            cout << "Found: " << e.type << " - " << e.description << "\n";
            found = true;
            break;
        }
    }
    if (!found) cout << "Event not found in queue.\n";
}

void reports() {
    cout << "\nReports\n";
    cout << "Total events processed: " << totalProcessed << "\n";

    map<string, int> emergencyCounts;
    for (auto &e : eventHistory) emergencyCounts[e.type]++;

    if (!emergencyCounts.empty()) {
        auto most = max_element(emergencyCounts.begin(), emergencyCounts.end(),
            [](const auto &a, const auto &b) { return a.second < b.second; });
        cout << "Most common event type: " << most->first << " (" << most->second << ")\n";
    }

    double totalResp = accumulate(eventHistory.begin(), eventHistory.end(), 0.0,
        [](double sum, const Event &e) { return sum + e.responseTime; });
    if (!eventHistory.empty())
        cout << "Average response time: " << totalResp / eventHistory.size() << "s\n";

    int activeComps = count_if(components.begin(), components.end(),
        [](CityComponent *c) { return c->getStatus().find("ACTIVE") != string::npos; });
    cout << "Active components: " << activeComps << "/" << components.size() << "\n";
}

//Main
int main() {
    srand(time(nullptr));

    loadEngineers();
    loadEvents();
    loadLogs();
    loadConfig();

    components.push_back(new PowerSystem(1, "Power Grid", 85.0));
    components.push_back(new TransportSystem(2, "Traffic Control", 50));
    components.push_back(new HealthSystem(3, "Hospitals", 10));
    components.push_back(new SecuritySystem(4, "Security Network", 2));

    Engineer current;
    bool loggedIn = false;
    string user, pass;

    cout << "NeoVerse AI City Survival System\n";
    while (!loggedIn) {
        cout << "\nUsername (or 0 to exit): "; cin >> user;
        if (user == "0") return 0;
        cout << "Password: "; cin >> pass;
        if (authenticate(user, pass, current)) {
            loggedIn = true;
            cout << "Login successful. Welcome " << current.getUsername()
                 << " (" << current.getClearance() << " clearance)\n";
        } else {
            cout << "Invalid credentials.\n";
        }
    }

    int choice;
    do {
        cout << "\nMain Menu\n";
        cout << "1. View sensor data\n";
        cout << "2. Add sensor reading\n";
        cout << "3. Remove sensor reading\n";
        cout << "4. Sort/analyse sensors\n";
        cout << "5. Add event\n";
        cout << "6. Process next event (FIFO)\n";
        cout << "7. Add emergency override\n";
        cout << "8. Resolve emergency (LIFO)\n";
        cout << "9. Search event by ID\n";
        cout << "10. Reports\n";
        cout << "11. Export logs to CSV\n";
        cout << "12. Save all data\n";
        cout << "0. Exit\n";
        cout << "Choice: "; cin >> choice;

        switch (choice) {
            case 1: viewSensorData(); break;
            case 2: addSensorReading(); break;
            case 3: removeSensorReading(); break;
            case 4: sortAndAnalyseSensors(); break;
            case 5: addEvent(); break;
            case 6: processEvent(); break;
            case 7: addEmergency(); break;
            case 8: resolveEmergency(); break;
            case 9: searchEvent(); break;
            case 10: reports(); break;
            case 11: exportLogsCSV(); break;
            case 12:
                saveEngineers(); saveEvents(); saveLogs(); saveConfig();
                cout << "Data saved.\n";
                break;
            case 0:
                saveEngineers(); saveEvents(); saveLogs(); saveConfig();
                cout << "Exiting...\n";
                break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    for (auto c : components) delete c;
    return 0;
}