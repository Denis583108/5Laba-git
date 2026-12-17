#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include <random>
#include <memory>

using namespace std;

class Base {
private:
	string nameClass;
	string evenOdd;
	string typeClass;

public:
	Base() {
		nameClass = "Base";
		evenOdd = "Четный";
		typeClass = "Базовый";
	}

	virtual void printInfo() const {
		cout << "Имя класса: " << nameClass << endl;
		cout << "Четность числа: " << evenOdd << endl;
		cout << "Тип класса: " << typeClass << endl;
	}

	virtual ~Base() = default;

};

class Derived : public Base {
public:
	Derived() : Base() {}
	
	void printInfo() const override {
		cout << "Имя класса: Derived\n";
		cout << "Четность числа: Нечетный\n";
		cout << "Тип класса: Производный\n";
	}
};

using Storage = vector<unique_ptr<Base>>;

template <typename T>
void add(const T& object, Storage& storage) {

	storage.push_back(make_unique<T>(object));
}

int main()
{
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	setlocale(LC_ALL, ".UTF8");
	mt19937 gen(random_device{}());
	uniform_int_distribution<int> dist(1, 100);
	Storage storage;
	int randomNumber;
	for (int i = 0; i < 10; i++)
	{
		randomNumber = dist(gen);
		if (randomNumber % 2 == 0)
		{
			Base base;
			cout << "Число " << randomNumber << " четное" << endl;
			add(base, storage);
		}
		else
		{
			Derived derived;
			cout << "Число " << randomNumber << " нечетное" << endl;
			add(derived, storage);
		}
	}

	for (const auto& object : storage) {
		object->printInfo();
		cout << endl;
	}
}

