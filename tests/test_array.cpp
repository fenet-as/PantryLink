#include <iostream>
#include "custom_array.hpp"

using namespace std;

int main() {
    CustomArray<int> numbers;

    numbers.pushBack(10);
    numbers.pushBack(20);
    numbers.pushBack(30);

    for (int i = 0; i < numbers.size(); i++) {
        cout << numbers.get(i) << " ";
    }

    cout << "\nSize: " << numbers.size();
    cout << "\nCapacity: " << numbers.capacity();

    numbers.removeAt(1);

    cout << "\nAfter removing index 1: ";

    for (int i = 0; i < numbers.size(); i++) {
        cout << numbers.get(i) << " ";
    }

    return 0;
}