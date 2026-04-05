#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

// ================= ВВОД =================
int inputInt() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка! Введите число: ";
    }
    return x;
}

// ================= ГЕНЕРАЦИЯ =================
vector<int> randomArray(int n) {
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        a[i] = rand() % 2001 - 1000;
    return a;
}

// ================= СОРТИРОВКИ =================
void insertionSort(vector<int> a, long long &comp, long long &swap, double &time) {
    clock_t start = clock();

    for (int i = 1; i < a.size(); i++) {
        int key = a[i];
        int j = i - 1;

        while (j >= 0 && (++comp && a[j] > key)) {
            a[j + 1] = a[j];
            swap++;
            j--;
        }
        a[j + 1] = key;
    }

    clock_t end = clock();
    time = (double)(end - start) / CLOCKS_PER_SEC;
}

void selectionSort(vector<int> a, long long &comp, long long &swap, double &time) {
    clock_t start = clock();

    for (int i = 0; i < a.size() - 1; i++) {
        int min = i;
        for (int j = i + 1; j < a.size(); j++) {
            comp++;
            if (a[j] < a[min])
                min = j;
        }
        if (min != i) {
            std::swap(a[i], a[min]);
            swap++;
        }
    }

    clock_t end = clock();
    time = (double)(end - start) / CLOCKS_PER_SEC;
}

void bubbleSort(vector<int> a, long long &comp, long long &swap, double &time) {
    clock_t start = clock();

    for (int i = 0; i < a.size() - 1; i++) {
        for (int j = 0; j < a.size() - i - 1; j++) {
            comp++;
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                swap++;
            }
        }
    }

    clock_t end = clock();
    time = (double)(end - start) / CLOCKS_PER_SEC;
}

// quick sort
void quick(vector<int> &a, int l, int r, long long &comp, long long &swap) {
    int i = l, j = r;
    int p = a[(l + r) / 2];

    while (i <= j) {
        while (a[i] < p) { comp++; i++; }
        while (a[j] > p) { comp++; j--; }

        if (i <= j) {
            std::swap(a[i], a[j]);
            swap++;
            i++; j--;
        }
    }

    if (l < j) quick(a, l, j, comp, swap);
    if (i < r) quick(a, i, r, comp, swap);
}

void quickSort(vector<int> a, long long &comp, long long &swap, double &time) {
    clock_t start = clock();

    quick(a, 0, a.size() - 1, comp, swap);

    clock_t end = clock();
    time = (double)(end - start) / CLOCKS_PER_SEC;
}

// ================= ЧАСТИЧНЫЕ =================
vector<int> partial(int n, int percent) {
    vector<int> a = randomArray(n);

    // полностью сортируем
    sort(a.begin(), a.end());

    int k = n * percent / 100;

    // перемешиваем только часть через rand()
    for (int i = k; i < n; i++) {
        int j = k + rand() % (n - k);
        swap(a[i], a[j]);
    }

    return a;
}

// ================= ПУНКТ 1 =================
void task1() {
    cout << "\n=== ПУНКТ 1 ===\n";

    int sizes[6] = {20, 500, 1000, 3000, 5000, 10000};

    for (int s = 0; s < 6; s++) {
        int n = sizes[s];
        cout << "\nРазмер: " << n << endl;

        vector<int> base = randomArray(n);

        for (int method = 0; method < 4; method++) {
            long long comp = 0, swap = 0;
            double time = 0;

            if (method == 0) insertionSort(base, comp, swap, time);
            if (method == 1) selectionSort(base, comp, swap, time);
            if (method == 2) bubbleSort(base, comp, swap, time);
            if (method == 3) quickSort(base, comp, swap, time);

            cout << (method==0?"Insertion":
                     method==1?"Selection":
                     method==2?"Bubble":"Quick")
                 << " | C=" << comp
                 << " S=" << swap
                 << " T=" << time << endl;
        }
    }
}

// ================= ПУНКТ 2 =================
void task2() {
    cout << "\n=== ПУНКТ 2 ===\nВведите N: ";
    int n = inputInt();

    vector<vector<int>> arrs;

    arrs.push_back(randomArray(n));

    vector<int> sorted = arrs[0];
    sort(sorted.begin(), sorted.end());
    arrs.push_back(sorted);

    vector<int> rev = sorted;
    reverse(rev.begin(), rev.end());
    arrs.push_back(rev);

    arrs.push_back(partial(n,25));
    arrs.push_back(partial(n,50));
    arrs.push_back(partial(n,75));

    string names[6] = {"Random","Sorted","Reversed","25%","50%","75%"};

    for (int i = 0; i < 6; i++) {
        cout << "\n" << names[i] << endl;

        for (int m = 0; m < 4; m++) {
            long long comp = 0, swap = 0;
            double time = 0;

            if (m == 0) insertionSort(arrs[i], comp, swap, time);
            if (m == 1) selectionSort(arrs[i], comp, swap, time);
            if (m == 2) bubbleSort(arrs[i], comp, swap, time);
            if (m == 3) quickSort(arrs[i], comp, swap, time);

            cout << (m==0?"Insertion":
                     m==1?"Selection":
                     m==2?"Bubble":"Quick")
                 << " | S=" << swap
                 << " T=" << time << endl;
        }
    }
}

// ================= ПУНКТ 3 =================
void conclusion() {
    cout << "\n=== ВЫВОД ===\n";
    cout << "Quick Sort быстрее (O(n log n)).\n";
    cout << "Остальные — O(n^2), поэтому медленнее.\n";
    cout << "Insertion хорош на почти отсортированных данных.\n";
}

// ================= ВАРИАНТ 28 =================
void variant28() {
    cout << "\n=== ВАРИАНТ 28 ===\n";

    int a[15];
    cout << "Введите 15 чисел:\n";

    for (int i = 0; i < 15; i++) {
        cout << "a[" << i << "] = ";
        a[i] = inputInt();
    }

    long long comp = 0, swap = 0;

    for (int i = 1; i < 15; i++) {
        int key = a[i];
        int j = i - 1;

        while (j >= 0 && (++comp && abs(a[j]) > abs(key))) {
            a[j + 1] = a[j];
            swap++;
            j--;
        }
        a[j + 1] = key;
    }

    cout << "Результат:\n";
    for (int i = 0; i < 15; i++)
        cout << a[i] << " ";

    cout << "\nСравнения: " << comp;
    cout << "\nПерестановки: " << swap << endl;
}

// ================= MAIN =================
int main() {
    srand(time(0));

    task1();
    task2();
    conclusion();
    variant28();

    return 0;
}