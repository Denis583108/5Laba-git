#include <iostream>
#include <string>
#include <Windows.h>
#include <stdexcept>
#include <limits>

using namespace std;


int checkAdd(int a, int b) {
    if (b > 0 &&a > (numeric_limits<int>::max)() - b) {
        throw overflow_error("Integer overflow occurred during addition.");
    }
    if (b < 0 && a < (numeric_limits<int>::min)() - b) {
        throw overflow_error("Integer underflow occurred during addition.");
	}
    return a + b;
}
template <typename T>
class Storage {
private:
    T** mas;
    int size;

public:
    Storage(int size) : mas(nullptr), size(size) {
        if (size < 0) {
            throw invalid_argument("Размер не может быть отрицательным");
        }
        mas = new T * [size] {};
    }

    Storage(const Storage&) = delete;
    Storage& operator=(const Storage&) = delete;

    T*& operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range");
		}
        return mas[index];
    }

    ~Storage() {
        delete[] mas;
    }

};

class People {
private:
    string name;
    int age;

public:
    People(string name, int age) : name(name), age(age) {}

    virtual void printInfo() const {
        cout << "Имя: " << name << endl;
        cout << "Возраст: " << age << endl;
    }

    virtual ~People() = default;
};

class Working: public People {
private:
    string profession;
    int experience;

public:
    Working(string name, int age, string profession, int experience) : People(name, age),
        profession(profession), experience(experience){}

    void printInfo() const override{
        cout << "Рабочий:" << endl;
        People::printInfo();
        cout << "Профессия: " << profession << " - Стаж работы: " << experience << endl;
    }

};

class Student : public People {
    string nameUniversity;
    string speciality;
    int course;

public:
    Student(string name, int age, string nameUniversity, string speciality, int course) : People(name, age),
        nameUniversity(nameUniversity), speciality(speciality), course(course) {}

    void printInfo() const override {
        cout << "Студент:" << endl;
        People::printInfo();
        cout << "Название университета: " << nameUniversity << " - Специальность: " << speciality << " - Курс" << course << endl;
    }
};

class Schoolboy : public People {
    string nameSchool;
    string className;
    int classNumber;

public:
    Schoolboy(string name, int age, string nameSchool, string className, int classNumber) : People(name, age),
        nameSchool(nameSchool), className(className), classNumber(classNumber) {}

    void printInfo() const override {
        cout << "Школьник:" << endl;
        People::printInfo();
        cout << "Название школы: " << nameSchool << " - Название класса: " << className << " - Номер класса: " << classNumber << endl;
    }
};

class Preschooler : public People {
    string nameKindergarten;
    string favoriteToy;

public:
    Preschooler(string name, int age, string nameKindergarten, string favoriteToy) : People(name, age),
        nameKindergarten(nameKindergarten), favoriteToy(favoriteToy) {}

    void printInfo() const override {
        cout << "Дошкольник:" << endl;
        People::printInfo();
        cout << "Название детского садика: " << nameKindergarten << " - Любимая игрушка: " << favoriteToy << endl;
    }
};

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");

    Student student("Анна", 19, "БГУ",
        "Программирование", 2);

    Working worker("Олег", 35, "Инженер", 10);

    Schoolboy schoolboy("Пётр", 12, "Школа № 5", "6А", 6);

    Preschooler preschooler("Маша", 5, "Детский сад Ромашка", "Мишка");

    Storage<Student> students(1);
    students[0] = &student;

    Storage<Working> workers(1);
    workers[0] = &worker;

    Storage<Schoolboy> schoolboys(1);
    schoolboys[0] = &schoolboy;

    Storage<Preschooler> preschoolers(1);
    preschoolers[0] = &preschooler;

    students[0]->printInfo();
    cout << endl;

    workers[0]->printInfo();
	cout << endl;

    schoolboys[0]->printInfo();
    cout << endl;

    preschoolers[0]->printInfo();
    cout << endl;

	cout << "Попытка доступа к несуществующему индексу в массиве студентов:" << endl;

    try {
		students[5] = nullptr; // Попытка доступа к несуществующему индексу

    }
    catch (const out_of_range& e) {
        cerr << "Ошибка: " << e.what() << endl;
	}

	cout << endl;
	cout << "Попытка сложения, вызывающая переполнение:" << endl;

    try {
		int result = checkAdd((numeric_limits<int>::max)(), 1); // Попытка сложения, вызывающая переполнение
		cout << "Результат сложения: " << result << endl;
    }

    catch (const overflow_error& e) {
        cerr << "Ошибка: " << e.what() << endl;
	}
}


