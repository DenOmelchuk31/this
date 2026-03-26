#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Human {
private:
    char* name;
    int age;
public:
    Human(const char* name = "", int age = 0) {
        this->name = new char[strlen(name) + 1];
        strcpy(this->name, name);
        this->age = age;
    }

    Human(const Human& other) {
        this->name = new char[strlen(other.name) + 1];
        strcpy(this->name, other.name);
        this->age = other.age;
    }

    Human& operator=(const Human& other) {
        if (this != &other) {
            delete[] name;
            name = new char[strlen(other.name) + 1];
            strcpy(name, other.name);
            age = other.age;
        }
        return *this;
    }

    ~Human() {
        delete[] name;
    }

    void print() const {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << '\n';
    }
};

class Kvart {
private:
    int number;
    int count;
    Human* persons;
public:
    Kvart(int number = 0, int count = 0) {
        this->number = number;
        this->count = count;
        persons = new Human[count];
    }

    Kvart(const Kvart& other) {
        this->number = other.number;
        this->count = other.count;
        persons = new Human[count];
        for (int i = 0; i < count; i++) {
            persons[i] = other.persons[i];
        }
    }

    Kvart& operator=(const Kvart& other) {
        if (this != &other) {
            delete[] persons;
            number = other.number;
            count = other.count;
            persons = new Human[count];
            for (int i = 0; i < count; i++) {
                persons[i] = other.persons[i];
            }
        }
        return *this;
    }

    ~Kvart() {
        delete[] persons;
    }

    void setHuman(int index, const char* name, int age = 0) {
        if (index >= 0 && index < count) {
            persons[index] = Human(name, age);
        }
    }

    void print() const {
        cout << "Kvart: " << number << endl;
        for (int i = 0; i < count; i++) {
            persons[i].print();
        }
        cout << endl;
    }
};

class House {
private:
    Kvart* kvartura;
    int count;
public:
    House(int count = 0) {
        this->count = count;
        kvartura = new Kvart[count];
    }

    House(const House& other) {
        this->count = other.count;
        kvartura = new Kvart[count];
        for (int i = 0; i < count; i++) {
            kvartura[i] = other.kvartura[i];
        }
    }

    House& operator=(const House& other) {
        if (this != &other) {
            delete[] kvartura;
            count = other.count;
            kvartura = new Kvart[count];
            for (int i = 0; i < count; i++) {
                kvartura[i] = other.kvartura[i];
            }
        }
        return *this;
    }

    ~House() {
        delete[] kvartura;
    }

    void setKvart(int index, const Kvart& kvar) {
        if (index >= 0 && index < count) {
            kvartura[index] = kvar;
        }
    }

    void print() const {
        cout << "House:" << endl;
        for (int i = 0; i < count; i++) {
            kvartura[i].print();
        }
    }
};

int main() {
    Kvart k1(1, 2);
    k1.setHuman(0, "Oleg", 25);
    k1.setHuman(1, "Qwert", 30);

    Kvart k2(2, 1);
    k2.setHuman(0, "Asdff", 20);

    House h1(2);
    h1.setKvart(0, k1);
    h1.setKvart(1, k2);

    h1.print();

    House h2 = h1;
    h2.print();

    return 0;
}