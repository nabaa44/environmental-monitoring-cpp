#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Sensor {
private:
    int id;
    double value;
    inline static int count = 0;

protected:
    string location;
    virtual bool inRange(double v) const = 0;

public:
    Sensor(int i, string loc) : id(i), value(0), location(loc) {
        count++;
    }

    virtual ~Sensor() { count--; }

    bool update(double v) {
        if (!inRange(v)) return false;
        value = v;
        return true;
    }

    bool update() { return update(defaultValue()); }

    int getId() const { return id; }
    double getValue() const { return value; }
    static int getCount() { return count; }

    virtual string getType() const = 0;
    virtual double defaultValue() const = 0;
    virtual string getStatus() const = 0;

    void show() const {
        cout << id << " | " << location << " | "
             << getType() << " | " << value
             << " | " << getStatus() << endl;
    }
};

class TemperatureSensor : public Sensor {
protected:
    bool inRange(double v) const override {
        return v >= -50 && v <= 100;
    }
public:
    TemperatureSensor(int i, string l) : Sensor(i, l) { update(); }
    string getType() const override { return "Temperature"; }
    double defaultValue() const override { return 25; }
    string getStatus() const override {
        return getValue() > 35 ? "ALERT" : "Normal";
    }
};

class HumiditySensor : public Sensor {
protected:
    bool inRange(double v) const override {
        return v >= 0 && v <= 100;
    }
public:
    HumiditySensor(int i, string l) : Sensor(i, l) { update(); }
    string getType() const override { return "Humidity"; }
    double defaultValue() const override { return 50; }
    string getStatus() const override {
        return getValue() > 80 ? "ALERT" : "Normal";
    }
};

class AirQualitySensor : public Sensor {
protected:
    bool inRange(double v) const override {
        return v >= 0 && v <= 500;
    }
public:
    AirQualitySensor(int i, string l) : Sensor(i, l) { update(); }
    string getType() const override { return "Air Quality"; }
    double defaultValue() const override { return 40; }
    string getStatus() const override {
        return getValue() > 100 ? "ALERT" : "Normal";
    }
};

Sensor* findSensor(vector<Sensor*>& s, int id) {
    for (Sensor* p : s)
        if (p->getId() == id) return p;
    return nullptr;
}

int main() {
    vector<Sensor*> sensors;
    int choice;

    do {
        cout << "\n=== ENVIRONMENT MONITOR ===\n";
        cout << "1. Add Sensor\n2. Update Reading\n";
        cout << "3. Reset Sensor\n4. Show One Sensor\n";
        cout << "5. Delete Sensor\n6. Report\n0. Exit\nChoice: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            int type, id;
            string loc;
            cout << "Type (1 Temp, 2 Humidity, 3 Air): ";
            cin >> type;
            cout << "ID: "; cin >> id;
            cout << "Location: "; cin >> loc;

            if (!cin) break;
            if (id <= 0 || findSensor(sensors, id)) {
                cout << "Invalid ID!\n";
                continue;
            }

            if (type == 1) sensors.push_back(new TemperatureSensor(id, loc));
            else if (type == 2) sensors.push_back(new HumiditySensor(id, loc));
            else if (type == 3) sensors.push_back(new AirQualitySensor(id, loc));
            else cout << "Invalid type!\n";
        }
        else if (choice >= 2 && choice <= 5) {
            int id;
            cout << "Sensor ID: "; cin >> id;
            Sensor* s = findSensor(sensors, id);

            if (!s) {
                cout << "Sensor not found!\n";
                continue;
            }

            if (choice == 2) {
                double v;
                cout << "New reading: "; cin >> v;
                if (!cin) break;
                if (s->update(v)) s->show();
                else cout << "Invalid reading!\n";
            }
            else if (choice == 3) {
                s->update();
                s->show();
            }
            else if (choice == 5) {
                for (size_t i = 0; i < sensors.size(); i++) {
                    if (sensors[i] == s) {
                        delete s;
                        sensors.erase(sensors.begin() + i);
                        cout << "Deleted!\n";
                        break;
                    }
                }
            }
            else s->show();
        }
        else if (choice == 6) {
            int alerts = 0;
            for (Sensor* s : sensors) {
                s->show();
                if (s->getStatus() == "ALERT") alerts++;
            }
            cout << "Total Sensors: " << Sensor::getCount();
            cout << "\nTotal Alerts: " << alerts << endl;
        }
        else if (choice != 0) cout << "Invalid choice!\n";

    } while (choice != 0);

    for (Sensor* s : sensors) delete s;
    sensors.clear();

    cout << "Program ended.\n";
    return 0;
}
