#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;


class car {
private:
    int carNum;
    string carName;
    int age;
    string team;
    double speed;
    double capacity;

public:

    car(int num, string name, int a, string t, double s, double c) {
        setCarNum(num);
        setCarName(name);
        setAge(a);
        setTeam(t);
        setSpeed(s);
        setCapacity(c);
    }


    void setCarNum(int num) {
        if (num > 0) {
            carNum = num;
        }
        else {
            cout << "Invalid car number. It must be greater than 0." << endl;
        }
    }

    void setCarName(string name) {
        if (!name.empty()) {
            carName = name;
        }
        else {
            cout << "Invalid car name. It cannot be empty." << endl;
        }
    }

    void setAge(int a) {
        if (a > 0) {
            age = a;
        }
        else {
            cout << "Invalid car age. It must be positive." << endl;
        }
    }

    void setTeam(string t) {
        if (!t.empty()) {
            team = t;
        }
        else {
            cout << "Invalid car team. It cannot be empty." << endl;
        }
    }

    void setSpeed(double s) {
        if (s > 0) {
            speed = s;
        }
        else {
            cout << "Invalid car speed. It must be positive." << endl;
        }
    }

    void setCapacity(double c) {
        if (c > 0) {
            capacity = c;
        }
        else {
            cout << "Invalid car capacity. It must be positive." << endl;
        }
    }


    int getCarNum() const {
        return carNum;
    }

    string getCarName() const {
        return carName;
    }

    int getAge() const {
        return age;
    }

    string getTeam() const {
        return team;
    }

    double getSpeed() const {
        return speed;
    }

    double getCapacity() const {
        return capacity;
    }


    virtual double calculatePerformance() const = 0;

    virtual string getType() const = 0;

    virtual void displayInfo() const {
        cout << "Car Number: " << carNum << endl;
        cout << "Car Name: " << carName << endl;
        cout << "Car Age: " << age << endl;
        cout << "Car Team: " << team << endl;
        cout << "Car Speed: " << speed << endl;
        cout << "Car Capacity: " << capacity << endl;
    }


    virtual void saveToFile(ofstream& out) const {
        out << carNum << " "
            << carName << " "
            << age << " "
            << team << " "
            << speed << " "
            << capacity << "\n";
    }


    virtual ~car() {}
};

class Racer : public car {
private:
    int races;
    int laps;

public:

    Racer(int num, string name, int a, string t,
          double s, double c, int r, int l)
        : car(num, name, a, t, s, c)
    {
        setRaces(r);
        setLaps(l);
    }




    void setRaces(int r) {
        if (r >= 0) {
            races = r;
        }
        else {
            cout << "Races cannot be negative." << endl;
        }
    }

    void setLaps(int l) {
        if (l >= 0) {
            laps = l;
        }
        else {
            cout << "Laps cannot be negative." << endl;
        }
    }

    int getRaces() const {
        return races;
    }

    int getLaps() const {
        return laps;
    }

    double calculatePerformance() const override {
        return (getSpeed() * 10.0) +
               (getCapacity() * 1.0);
    }
    string getType() const override {
        return "Racer";
    }

    void displayInfo() const override {

        car::displayInfo();

        cout << "Type: Racer" << endl;
        cout << "Races Completed: " << races << endl;
        cout << "Laps Completed: " << laps << endl;
        cout << "Performance Score: "
             << calculatePerformance() << endl;
    }
    void saveToFile(ofstream& out) const override {

        car::saveToFile(out);

        out << races << " "
            << laps << "\n";
    }
};
class SupportVehicle : public car {
private:
    int crew;
    double reliability;

public:

    SupportVehicle(int num, string name, int a, string t,
                   double s, double c, int cr, double rel)
        : car(num, name, a, t, s, c)
    {
        setCrew(cr);
        setReliability(rel);
    }

    void setCrew(int cr) {

        if (cr > 0) {
            crew = cr;
        }
        else {
            cout << "Crew size must be positive." << endl;
        }
    }

    void setReliability(double rel) {

        if (rel >= 0 && rel <= 10) {
            reliability = rel;
        }
        else {
            cout << "Reliability must be between 0 and 10." << endl;
        }
    }
  
    int getCrew() const {
        return crew;
    }

    double getReliability() const {
        return reliability;
    }

    double calculatePerformance() const override {

        return (getSpeed() * 5.0) +
               (getCapacity() * 5.0);
    }

    string getType() const override {

        return "Support Vehicle";
    }

    void displayInfo() const override {

        car::displayInfo();

        cout << "Type: Support Vehicle" << endl;
        cout << "Crew Size: " << crew << endl;
        cout << "Reliability: " << reliability << endl;
        cout << "Performance Score: "
             << calculatePerformance() << endl;
    }

    void saveToFile(ofstream& out) const override {

        car::saveToFile(out);

        out << crew << " "
            << reliability << "\n";
    }
};

class Garage {
private:
    vector<car*> cars;

public:

    ~Garage() {
        for (car* c : cars) {
            delete c;
        }
    }
    bool numberExists(int number) {

        for (car* c : cars) {

            if (c->getCarNum() == number) {
                return true;
            }
        }

        return false;
    }

    void checkIn() {

        int number;
        string name;
        int age;
        string team;
        double speed;
        double capacity;
        int type;

        cout << "\n===== CHECK IN CAR =====\n";

        cout << "Car Number: ";
        cin >> number;

        if (numberExists(number)) {
            cout << "This car number already exists!\n";
            return;
        }

        cin.ignore();

        cout << "Full Name: ";
        getline(cin, name);

        cout << "Age: ";
        cin >> age;

        cin.ignore();

        cout << "Racing Team: ";
        getline(cin, team);

        cout << "Speed: ";
        cin >> speed;

        cout << "Capacity: ";
        cin >> capacity;

        cout << "\n1. Racer\n";
        cout << "2. Support Vehicle\n";
        cout << "Choose type: ";
        cin >> type;


        if (type == 1) {

            int races;
            int laps;

            cout << "Races Completed: ";
            cin >> races;

            cout << "Laps Completed: ";
            cin >> laps;

            cars.push_back(
                new Racer(
                    number,
                    name,
                    age,
                    team,
                    speed,
                    capacity,
                    races,
                    laps
                )
            );

        }

        else if (type == 2) {

            int crew;
            double reliability;

            cout << "Crew Size: ";
            cin >> crew;

            cout << "Reliability Rating (0-10): ";
            cin >> reliability;

            cars.push_back(
                new SupportVehicle(
                    number,
                    name,
                    age,
                    team,
                    speed,
                    capacity,
                    crew,
                    reliability
                )
            );

        }

        else {

            cout << "Invalid type!\n";
            return;
        }

        cout << "\nCar Checked In Successfully!\n";
    }

    void viewGarage() {

        if (cars.empty()) {

            cout << "\nGarage is empty.\n";
            return;
        }

        cout << "\n===== GARAGE =====\n";

        for (car* c : cars) {

            c->displayInfo();

            cout << endl;
        }
    }

    void findCar() {

        int number;

        cout << "\nEnter car number: ";
        cin >> number;

        for (car* c : cars) {

            if (c->getCarNum() == number) {

                cout << "\nCar Found!\n";
                c->displayInfo();
                return;
            }
        }

        cout << "Car not found.\n";
    }
    void retire() {

        int number;

        cout << "\nEnter car number to retire: ";
        cin >> number;


        for (int i = 0; i < cars.size(); i++) {

            if (cars[i]->getCarNum() == number) {

                cout << "\nCar Found:\n";
                cars[i]->displayInfo();

                char answer;

                cout << "\nAre you sure? (y/n): ";
                cin >> answer;

                if (answer == 'y' || answer == 'Y') {

                    delete cars[i];

                    cars.erase(cars.begin() + i);

                    cout << "Car retired successfully!\n";
                }

                else {

                    cout << "Retirement cancelled.\n";
                }

                return;
            }
        }

        cout << "Car not found.\n";
    }

    void report() {

        if (cars.empty()) {

            cout << "\nGarage is empty.\n";
            return;
        }
        double totalPerformance = 0;
        for (car* c : cars) {

            totalPerformance +=
                c->calculatePerformance();
        }
        double average =
            totalPerformance / cars.size();


        cout << "\n===== GARAGE REPORT =====\n";

        cout << "Total Cars: "
             << cars.size() << endl;

        cout << "Average Performance: "
             << average << endl;
    }
};

int main() {

    Garage garage;

    int choice;

    do {

        cout << "\n";
        cout << "=================================\n";
        cout << "   RADIATOR SPRINGS GARAGE\n";
        cout << "=================================\n";

        cout << "1. Check In a Car\n";
        cout << "2. View Garage\n";
        cout << "3. Find a Car\n";
        cout << "4. Retire a Car\n";
        cout << "5. Garage Report\n";
        cout << "6. Exit\n";

        cout << "Choose: ";
        cin >> choice;


        switch (choice) {

            case 1:
                garage.checkIn();
                break;

            case 2:
                garage.viewGarage();
                break;

            case 3:
                garage.findCar();
                break;

            case 4:
                garage.retire();
                break;

            case 5:
                garage.report();
                break;

            case 6:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 6);
    return 0;
}1