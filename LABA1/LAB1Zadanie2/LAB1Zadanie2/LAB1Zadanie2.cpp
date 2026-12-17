#include <iostream>
#include <clocale>
#include <windows.h>

class Library {
private:
	std::string name;
	std::string title;
    unsigned char type;
public:
    Library(std::string author, std::string bookTitle, unsigned char bookType)
    {
        name = author;
        title = bookTitle;
        type = bookType;
    }

    int getType()
    {
        return type;
    }

    void print()
    {
        std::cout << "Author: " << name << std::endl;
        std::cout << "Title: " << title << std::endl;
        std::cout << "Type: " << (type == 1 ? "Fiction \n" : "Technical \n") << std::endl;
	}
};

void countWithSwitch(Library** books, int size)
{
    int fiction = 0;
    int technical = 0;

    for (int i = 0; i < size; i++)
    {
        switch (books[i]->getType())
        {
        case 1:
            fiction++;
            break;

        case 2:
            technical++;
            break;
        }
    }

    std::cout << "fiction books: " << fiction << std::endl;
    std::cout << "technical books: " << technical << std::endl;
}

void countWithoutSwitch(Library** books, int size)
{
    int fiction = 0;
    int technical = 0;

    for (int i = 0; i < size; i++)
    {
        if (books[i]->getType() == 1)
        {
            fiction++;
        }
        else if (books[i]->getType() == 2)
        {
            technical++;
        }
    }

    std::cout << "fiction books: " << fiction << std::endl;
    std::cout << "technical books: " << technical << std::endl;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");
    Library** books = new Library* [4];

    books[0] = new Library("Лев Толстой", "Война и мир", 1);
    books[1] = new Library("Агата Кристи", "Убийство в Восточном экспрессе", 1);
    books[2] = new Library("Бьярне Страуструп", "Язык программирования C++", 2);
    books[3] = new Library("Герберт Шилдт", "C++: базовый курс", 2);

    for (int i = 0; i < 4; i++){
        books[i]->print();
}

    std::cout << "Using switch" << std::endl;

    countWithSwitch(books, 4);

    std::cout << "\nWithout using switch" << std::endl;

    countWithoutSwitch(books, 4);

    for (int i = 0; i < 4; i++) {
        delete books[i];
    }

    delete[] books;
}

