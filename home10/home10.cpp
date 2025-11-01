// home10.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
using namespace std;

int* z1_1(int size) {
    return new int[size];
}

void z1_2(int* arr, int size, int def = 0) {
    for (int i = 0; i < size; i++) {
        arr[i] = def;
    }
}

void z1_3(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) {
            cout << ", ";
        }
    }
    cout << endl;
}

void z1_4(int* arr) {
    delete[] arr;
}

int* z1_5(int* arr, int& size, int num) {
    int* newArr = new int[size + 1];

    for (int i = 0; i < size; i++) {
        newArr[i] = arr[i];
    }
    newArr[size] = num;
    size++;

    delete[] arr;
    return newArr;
}

int* z1_6(int* arr, int& size, int id, int num) {
    if (id < 0 || id > size) {
        cout << "Невірний індекс!" << endl;
        return arr;
    }

    int* newArr = new int[size + 1];

    for (int i = 0; i < id; i++) {
        newArr[i] = arr[i];
    }

    newArr[id] = num;

    for (int i = id; i < size; i++) {
        newArr[i + 1] = arr[i];
    }

    size++;
    delete[] arr;
    return newArr;
}

int* z1_7(int* arr, int& size, int id) {
    if (id < 0 || id >= size) {
        cout << "Невірний індекс!" << endl;
        return arr;
    }

    if (size == 1) {
        delete[] arr;
        size = 0;
        return nullptr;
    }

    int* newArr = new int[size - 1];

    for (int i = 0; i < id; i++) {
        newArr[i] = arr[i];
    }

    for (int i = id + 1; i < size; i++) {
        newArr[i - 1] = arr[i];
    }

    size--;
    delete[] arr;
    return newArr;
}



int* z2(int* arr, int size, int& newSize) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        int n = arr[i];
        if (n < 2) { count++; continue; }
        if (n == 2) continue;
        if (n % 2 == 0) { count++; continue; }

        bool prime = true;
        for (int j = 3; j * j <= n; j += 2) {
            if (n % j == 0) { prime = false; break; }
        }
        if (!prime) count++;
    }

    int* newArr = new int[count];
    newSize = 0;

    for (int i = 0; i < size; i++) {
        int n = arr[i];
        if (n < 2) { newArr[newSize++] = n; continue; }
        if (n == 2) continue;
        if (n % 2 == 0) { newArr[newSize++] = n; continue; }

        bool prime = true;
        for (int j = 3; j * j <= n; j += 2) {
            if (n % j == 0) { prime = false; break; }
        }
        if (!prime) newArr[newSize++] = n;
    }

    return newArr;
}


void separateArrays(int* arr, int size, int*& pos, int& pCount, int*& neg, int& nCount, int*& zero, int& zCount) {
    pCount = nCount = zCount = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > 0) pCount++;
        else if (arr[i] < 0) nCount++;
        else zCount++;
    }

    pos = new int[pCount];
    neg = new int[nCount];
    zero = new int[zCount];

    int p = 0, n = 0, z = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > 0) pos[p++] = arr[i];
        else if (arr[i] < 0) neg[n++] = arr[i];
        else zero[z++] = arr[i];
    }
}

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    //# 1
    cout << "#1\n";
    int size = 5;
    int* arr = z1_1(size);
    z1_2(arr, size, 1);

    cout << "Масив: ";
    z1_3(arr, size);

    arr = z1_5(arr, size, 10);
    cout << "Масив + 10: ";
    z1_3(arr, size);

    arr = z1_6(arr, size, 2, 99);
    cout << "Масив + 99 на 2 позицію: ";
    z1_3(arr, size);

    arr = z1_7(arr, size, 1);
    cout << "Видалення елементу з індексом 1: ";
    z1_3(arr, size);

    //# 2
    cout << "#2\n";
    int arr1[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    int size1 = 10;

    int newSize;
    int* result1 = z2(arr1, size1, newSize);

    cout << "Без простих: ";
    for (int i = 0; i < newSize; i++) cout << result1[i] << " ";
    cout << endl;

    //# 3
    cout << "#3\n";
    int arr2[] = { 5, -2, 0, 8, -1, 0, 3, -7, 4 };
    int size2 = 9;

    int* pos, * neg, * zero;
    int pCount, nCount, zCount;

    separateArrays(arr2, size2, pos, pCount, neg, nCount, zero, zCount);

    cout << "Додатні: ";
    for (int i = 0; i < pCount; i++) cout << pos[i] << " ";
    cout << "\nВід'ємні: ";
    for (int i = 0; i < nCount; i++) cout << neg[i] << " ";
    cout << "\nНулі: ";
    for (int i = 0; i < zCount; i++) cout << zero[i] << " ";

    // Очищення пам'яті
    delete[] result1;
    delete[] pos;
    delete[] neg;
    delete[] zero;

}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
