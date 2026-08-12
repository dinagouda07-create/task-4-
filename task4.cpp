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
            } else {
                cout << "Invalid car number. It must be greater than 0." << endl;
            }
        }

        void setCarName(string name) {
            if (!name.empty()) {
                carName = name;
            } else {
                cout << "Invalid car name. It cannot be empty." << endl;
            }
        }

        void setAge(int a) {
            if (a >= 0) {
                age = a;
            } else {
                cout << "Invalid car age. It must be a non-negative value." << endl;
            }
        }

        void setTeam(string t) {
            if (!t.empty()) {
                team = t;
            } else {
                cout << "Invalid car team. It cannot be empty." << endl;
            }
        }

        void setSpeed(double s) {
            if (s >= 0) {
                speed = s;
            } else {
                cout << "Invalid car speed. It must be a non-negative value." << endl;
            }
        }

        void setCapacity(double c) {
            if (c >= 0) {
                capacity = c;
            } else {
                cout << "Invalid car capacity. It must be a non-negative value." << endl;
            }
        }


        
        void get.name() {
            cout << "Car Name: " << carName << endl;
        }

        void get.age() {
            cout << "Car Age: " << age << endl;
        }       

        void get.team() {
            cout << "Car Team: " << team << endl;
        }

        void get.speed() {
            cout << "Car Speed: " << speed << endl;
        }

        void get.capacity() {
            cout << "Car Capacity: " << capacity << endl;
        }

        
        virtual double calculatePerformance() = 0;
        virtual string get_type() const = 0;
        virtual void displayInfo(){
            cout << "Car Number: " << carNum << endl;
            cout << "Car Name: " << carName << endl;
            cout << "Car Age: " << age << endl;
            cout << "Car Team: " << team << endl;
            cout << "Car Speed: " << speed << endl;
            cout << "Car Capacity: " << capacity << endl;
        }
        virtual ~Car() {}
        virtual void save_to_file(ofstream& out) {
            out << carNum << " " << carName << " " << age << " " << team << " " << speed << " " << capacity << "\n";
        }
    }



class Racer : public Car {
private:
    int races, laps;

public:
    Racer(string num, string name, int a, string t, double s, double c, int r, int l)
        : Car(num, name, a, t, s, c), races(r), laps(l) {}

    double calculate_Performance() const override {
        return (get_speed() * 10.0) + (get_capacity() * 1.0);
    }

    string get_type() const override { return "Racer"; }

    void display() const override {
        Car::display();
        cout << "Races: " << races << endl; 
        cout << "Laps: " << laps << endl;
        cout << "Performance Score: " << calculate_Performance() << endl;
    }

    void save_to_file(ofstream& out) const override {
        Car::save_to_file(out);
        out << races << " " << laps << "\n";
    }
};

class supportVehicle : public Car {
private:
    int crew;
double reliability;

public:
    supportVehicle(string num, string name, int a, string t, double s, double c, int cr, double rel)
        : Car(num, name, a, t, s, c), crew(cr), reliability(rel) {}

    double calculate_Performance() const override {
        return (get_speed() * 5.0) + (get_capacity() * 5.0);
    }

    string get_type() const override { return "Support Vehicle"; }

    void display() const override {
        Car::display();
        cout << "Crew: " << crew << endl;
        cout << "Reliability: " << reliability << endl;
        cout << "Performance Score: " << calculate_Performance() << endl;
    }
    void save_to_file(ofstream& out) const override {
        Car::save_to_file(out);
        out << crew << " " << reliability << "\n";
    }
};
m  xfd ckvm