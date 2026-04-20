#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

int inputInt(bool positive = true) {
    int value;
    while (true) {
        if (cin >> value) {
            cin.ignore(10000, '\n');

            if (!positive || value > 0) return value;
            cout << "Введите положительное число: ";
        } else {
            cout << "Ошибка! Повторите ввод: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
}

vector<int> randomArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++)
        arr[i] = rand() % 2001 - 1000;
    return arr;
}

vector<int> partialArray(int size, int percent) {
    vector<int> arr(size);

    for (int i = 0; i < size; i++)
        arr[i] = i;

    int sortedPart = size * percent / 100;

    for (int i = sortedPart; i < size; i++) {
        int j = sortedPart + rand() % (size - sortedPart);
        swap(arr[i], arr[j]);
    }

    return arr;
}

void insertionSort(vector<int> arr, long long &comparisons, long long &swaps, double &timeSec) {
    clock_t start = clock();

    for (int i = 1; i < arr.size(); i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                swaps++;
                j--;
            } else break;
        }
        arr[j + 1] = key;
    }
    timeSec = (double)(clock() - start) / CLOCKS_PER_SEC;
}

void selectionSort(vector<int> arr, long long &comparisons, long long &swaps, double &timeSec) {
    clock_t start = clock();

    for (int i = 0; i < arr.size() - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < arr.size(); j++) {
            comparisons++;
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }

        if (minIndex != i) {
            swap(arr[i], arr[minIndex]);
            swaps++;
        }
    }

    timeSec = (double)(clock() - start) / CLOCKS_PER_SEC;
}

void bubbleSort(vector<int> arr, long long &comparisons, long long &swaps, double &timeSec) {
    clock_t start = clock();
    for (int i = 0; i < arr.size() - 1; i++) {
        for (int j = 0; j < arr.size() - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }
    timeSec = (double)(clock() - start) / CLOCKS_PER_SEC;
}

void quickRec(vector<int> &arr, int left, int right,
              long long &comparisons, long long &swaps) {

    if (left >= right) return;
    int leftIndex = left, rightIndex = right;
    int pivot = arr[(left + right) / 2];
    while (leftIndex <= rightIndex) {

        while (true) {
            comparisons++;
            if (arr[leftIndex] < pivot) leftIndex++;
            else break;
        }

        while (true) {
            comparisons++;
            if (arr[rightIndex] > pivot) rightIndex--;
            else break;
        }

        if (leftIndex <= rightIndex) {
            swap(arr[leftIndex], arr[rightIndex]);
            swaps++;
            leftIndex++;
            rightIndex--;
        }
    }
    if (left < rightIndex) quickRec(arr, left, rightIndex, comparisons, swaps);
    if (leftIndex < right) quickRec(arr, leftIndex, right, comparisons, swaps);
}

void quickSort(vector<int> arr, long long &comparisons, long long &swaps, double &timeSec) {
    if (arr.empty()) return;
    clock_t start = clock();
    quickRec(arr, 0, (int)arr.size() - 1, comparisons, swaps);
    timeSec = (double)(clock() - start) / CLOCKS_PER_SEC;
}

void printHeader() {
    cout << left << setw(20) << "Метод" << setw(30) << " Сравнения" << setw(40) << " Перестановки" << setw(50) << " Время" << endl;
}

void printRow(string name, long long comparisons, long long swaps, double timeSec) {
    cout << left << setw(20) << name << setw(20) << comparisons << setw(20) << swaps << setw(50) << timeSec << endl;
}

void task1() {
    cout << "\n=== ПУНКТ 1 ===\n";

    int sizes[] = {20, 500, 1000, 3000, 5000, 10000};

    for (int size : sizes) {
        cout << "\nРазмер: " << size << endl;
        printHeader();

        vector<int> base = randomArray(size);

        long long comparisons, swaps;
        double timeSec;

        comparisons = swaps = 0; timeSec = 0;
        insertionSort(base, comparisons, swaps, timeSec);
        printRow("Insert", comparisons, swaps, timeSec);

        comparisons = swaps = 0; timeSec = 0;
        selectionSort(base, comparisons, swaps, timeSec);
        printRow("Select", comparisons, swaps, timeSec);

        comparisons = swaps = 0; timeSec = 0;
        bubbleSort(base, comparisons, swaps, timeSec);
        printRow("Bubble", comparisons, swaps, timeSec);

        comparisons = swaps = 0; timeSec = 0;
        quickSort(base, comparisons, swaps, timeSec);
        printRow("Quick", comparisons, swaps, timeSec);
    }
}

void task2() {
    cout << "\n=== ПУНКТ 2 ===\nВведите размер массива: ";
    int size = inputInt();

    vector<vector<int>> arrays;
    vector<int> random = randomArray(size);
    arrays.push_back(random);

    vector<int> sorted = random;
    sort(sorted.begin(), sorted.end());
    arrays.push_back(sorted);

    vector<int> reversed = sorted;
    reverse(reversed.begin(), reversed.end());
    arrays.push_back(reversed);

    arrays.push_back(partialArray(size, 25));
    arrays.push_back(partialArray(size, 50));
    arrays.push_back(partialArray(size, 75));

    string names[] = {"Random", "Sorted", "Reversed", "25%", "50%", "75%"};
    for (int i = 0; i < 6; i++) {
        cout << "\nТип: " << names[i] << endl;
        printHeader();

        long long comparisons, swaps;
        double timeSec;

        comparisons = swaps = 0; timeSec = 0;
        insertionSort(arrays[i], comparisons, swaps, timeSec);
        printRow("Insert", comparisons, swaps, timeSec);

        comparisons = swaps = 0; timeSec = 0;
        selectionSort(arrays[i], comparisons, swaps, timeSec);
        printRow("Select", comparisons, swaps, timeSec);

        comparisons = swaps = 0; timeSec = 0;
        bubbleSort(arrays[i], comparisons, swaps, timeSec);
        printRow("Bubble", comparisons, swaps, timeSec);

        comparisons = swaps = 0; timeSec = 0;
        quickSort(arrays[i], comparisons, swaps, timeSec);
        printRow("Quick", comparisons, swaps, timeSec);
    }
}

void conclusion() {
    cout << "\n=== ВЫВОД ===\n";
    cout << "Quick Sort оказался самым быстрым вариантом, особенно когда массивы большие,\n";
    cout << "Обычные квадратичные сортировки начинают тормозить, когда данных становится много,\n";
    cout << "Сортировка вставками неплохо работает, если массив уже почти отсортирован.\n";
}

void variant28() {
    cout << "\n=== ВАРИАНТ 28 ===\n";

    int arr[15];
    cout << "Введите 15 чисел:\n";

    for (int i = 0; i < 15; i++) {
        cout << "a[" << i << "] = ";
        arr[i] = inputInt(false);
    }

    long long comparisons = 0, swaps = 0;

    for (int i = 1; i < 15; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (abs(arr[j]) > abs(key)) {
                arr[j + 1] = arr[j];
                swaps++;
                j--;
            } else break;
        }
        arr[j + 1] = key;
    }

    cout << "Результат:\n";
    for (int i = 0; i < 15; i++)
        cout << arr[i] << " ";

    cout << "\nСравнения: " << comparisons;
    cout << "\nПерестановки: " << swaps << endl;
}

int main() {
    srand(time(0));

    task1();
    task2();
    conclusion();
    variant28();

    return 0;
}
