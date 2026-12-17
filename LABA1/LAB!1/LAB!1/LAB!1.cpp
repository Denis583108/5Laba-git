#include <iostream>
using namespace std;

int main()
{
    short* mas;
    mas = new short [10];
    for (int i = 0; i < 10; i++) {
        mas[i] = i;
    }
    cout << "Array start address: " << mas << endl;
    for (int i = 0; i < 10; i++) {
        cout << "Element: " << mas[i] << " - " << "Distance from the start of the array: " << &mas[i] - mas << endl;
    }

    delete[] mas;

    return 0;
}

