#include <iostream>
#include <string>
#include <clocale>
#include <windows.h>


using namespace std;

class Publication {
private: 
    string name;
    float price;

public:
    virtual ~Publication() = default;

    virtual void getdata() {
        cout << "Введите название публикации: ";
        getline(cin >> ws, name);

        cout << "Введите цену: ";
        cin >> price;

    }

    virtual void putdata() {
        cout << "Название: " << name << "\n" << "Цена: " << price << endl;
	}
};

class Sales {
private:
    float sales[3];
public:
    virtual ~Sales() = default;

    virtual void getdata() {
        cout << "Введите продажи за три месяца: ";
        for (int i = 0; i < 3; i++) {
            cin >> sales[i];
        }
    }
    virtual void putdata() {
        cout << "Продажи: ";
        for (int i = 0; i < 3; i++) {
            cout << sales[i] << " ";
        }
        cout << endl;
    }
};

class Book : public Publication, public Sales {
private:
    int pageCount;

public:
    void getdata() override {

        Publication::getdata();
        Sales::getdata();

        cout << "Введите количество страниц: ";
        cin >> pageCount;
    }

    void putdata() override {

        Publication::putdata();

        cout << "Количество страниц: " << pageCount << endl;

        Sales::putdata();
    }
    };

class Type : public Publication, public Sales {
    private:
        float time;

    public:

        void getdata() override {
            Publication::getdata();
            Sales::getdata();

			cout << "Введите время книги(в минутах): ";
            cin >> time;
        }

        void putdata() override {
            Publication::putdata();
            cout << "Длительность записи: " << time << " минут\n";
            Sales::putdata();
		}   
    };

int main()
    {
    SetConsoleCP(CP_UTF8);        
    SetConsoleOutputCP(CP_UTF8);  
    setlocale(LC_ALL, ".UTF8");
    Book book;
    Type audioBook;

    cout << "=== Ввод данных о бумажной книге ===\n";
    book.getdata();

    cout << "\n=== Ввод данных об аудиокниге ===\n";
    audioBook.getdata();

    cout << "\n=== Данные о книге ===\n";
    book.putdata();

    cout << "\n=== Данные об аудиокниге ===\n";
    audioBook.putdata();
}

