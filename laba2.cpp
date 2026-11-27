#include <iostream>
#include <random>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <windows.h>

using namespace std;
using namespace std::chrono;

const int N = 100; // size_arr 

// копирование
void copyArray(const int first[N], int second[N]) { 
    for (int i = 0; i < N; i++) {
        second[i] = first[i];
    }
}

// создание, заполнения массивов

void fillArrayRandom(int arr[N]) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(-99, 99);
    for (int i = 0; i < N; i++) {
        arr[i] = dist(gen);
    }
}

void fillArrayManual(int arr[N]) {
    cout << "Введите " << N << " целых чисел (через пробел или Enter):\n"; // в скобочках иишно 
    for (int i = 0; i < N; i++) {
        cin >> arr[i];
    }
}

void printArray(const int arr[N]) {
    for (int i = 0; i < N; i++) {
        cout << setw(4) << arr[i]; // красивый вывод == иишка 
        if ((i + 1) % 10 == 0) cout << "\n";
    }
}

//сортировки

void bubbleSort(int arr[N]) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void insertionSort(int arr[N]) {
    for (int i = 1; i < N; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void selectionSort(int arr[N]) {
    for (int i = 0; i < N - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < N; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        swap(arr[i], arr[minIdx]); // min_indx 
    }
}

void gnomeSort(int arr[N]) {
    int i = 0;
    while (i < N) {
        if (i == 0 || arr[i] >= arr[i - 1]) {
            i++;
        } else {
            swap(arr[i], arr[i - 1]);
            i--;
        }
    }
}

void quickSort(int arr[N], int left, int right) {
    int i = left;
    int j = right;
    int pivot = arr[(left + right) / 2];

    while (i <= j) {
        while (arr[i] < pivot) {
            i++;
        } // не видно . стиль хуйня 
        while (arr[j] > pivot) {
            j--;
        }

        if (i <= j) {
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }

    if (left < j) {
        quickSort(arr, left, j);
    }
    if (i < right) {
        quickSort(arr, i, right);
    }
}

void runSorts(const int original[N], int sortedArr[N]) {
    int copy[N];

    copyArray(original, copy);
    auto start = steady_clock::now();
    bubbleSort(copy);
    auto end = steady_clock::now();
    cout << "Пузырьковая:     " << duration_cast<nanoseconds>(end - start).count() << " нс\n";

    copyArray(original, copy);
    start = steady_clock::now();
    insertionSort(copy);
    end = steady_clock::now();
    cout << "Вставками:       " << duration_cast<nanoseconds>(end - start).count() << " нс\n";

    copyArray(original, copy);
    start = steady_clock::now();
    selectionSort(copy);
    end = steady_clock::now();
    cout << "Выбором:         " << duration_cast<nanoseconds>(end - start).count() << " нс\n";

    copyArray(original, copy);
    start = steady_clock::now();
    gnomeSort(copy);
    end = steady_clock::now();
    cout << "Гномья:          " << duration_cast<nanoseconds>(end - start).count() << " нс\n";

    copyArray(original, copy);
    start = steady_clock::now();
    quickSort(copy, 0, N - 1);
    end = steady_clock::now();
    cout << "Быстрая (Quick): " << duration_cast<nanoseconds>(end - start).count() << " нс\n";

    copyArray(copy, sortedArr);
    cout << "\nОтсортированный массив:\n";
    printArray(sortedArr);
}



// мин и макс 

void findMinMax(const int original[N], const int sortedArr[N]) {
    auto start = steady_clock::now();
    int minVal = original[0];
    int maxVal = original[0];
    for (int i = 1; i < N; i++) {
        if (original[i] < minVal) minVal = original[i];
        if (original[i] > maxVal) maxVal = original[i];
    }
    auto end = steady_clock::now();
    auto timeUnsorted = duration_cast<nanoseconds>(end - start).count();

    start = steady_clock::now();
    int minSorted = sortedArr[0];
    int maxSorted = sortedArr[N - 1];
    end = steady_clock::now();
    auto timeSorted = duration_cast<nanoseconds>(end - start).count();

    cout << "Неотсортированный: min = " << minVal << ", max = " << maxVal
         << " | Время: " << timeUnsorted << " нс\n";
    cout << "Отсортированный:   min = " << minSorted << ", max = " << maxSorted
         << " | Время: " << timeSorted << " нс\n";
}



// среднее + поиск
void findAverageMatches(const int original[N], const int sortedArr[N]) {
    int avg = static_cast<int>(round((sortedArr[0] + sortedArr[N - 1]) / 2.0));
    cout << "Среднее значение = " << avg << "\n";

    auto start = steady_clock::now();
    int countUnsorted = 0;
    cout << "Индексы в неотсортированном: ";
    for (int i = 0; i < N; i++) {
        if (original[i] == avg) {
            cout << i << " ";
            countUnsorted++;
        }
    }
    auto end = steady_clock::now();
    auto timeUnsorted = duration_cast<nanoseconds>(end - start).count();
    cout << "(всего: " << countUnsorted << ") | Время: " << timeUnsorted << " нс\n";

    start = steady_clock::now();
    int countSorted = 0;
    cout << "Индексы в отсортированном:   ";
    for (int i = 0; i < N; i++) {
        if (sortedArr[i] == avg) {
            cout << i << " ";
            countSorted++;
        } else if (sortedArr[i] > avg) {
            break;
        }
    }
    end = steady_clock::now();
    auto timeSorted = duration_cast<nanoseconds>(end - start).count();
    cout << "(всего: " << countSorted << ") | Время: " << timeSorted << " нс\n";
}




// элементы + сравнение с а и б
int lowerBoundIdx(const int arr[N], int target) {
    int left = 0, right = N;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] < target) left = mid + 1;
        else right = mid;
    }
    return left;
}

int upperBoundIdx(const int arr[N], int target) {
    int left = 0, right = N;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] <= target) left = mid + 1;
        else right = mid;
    }
    return left;
}

void countLessThanA(const int sortedArr[N]) {
    int a;
    cout << "Введите число a: ";
    cin >> a;

    int count = lowerBoundIdx(sortedArr, a);
    cout << "Количество элементов меньше " << a << ": " << count << "\n";
}

void countGreaterThanB(const int sortedArr[N]) {
    int b;
    cout << "Введите число b: ";
    cin >> b;

    int count = N - upperBoundIdx(sortedArr, b);
    cout << "Количество элементов больше " << b << ": " << count << "\n";
}





// бинарный и линейный поиски 
bool binarySearch(const int arr[N], int target) {
    int left = 0, right = N - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return true; 
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return false;
}

bool linearSearch(const int arr[N], int target) {
    for (int i = 0; i < N; i++) {
        if (arr[i] == target) return true;
    }
    return false;
}

void compareSearches(const int sortedArr[N]) {
    int target;
    cout << "Введите число для поиска: ";
    cin >> target;

    const int RUNS = 10000;
    bool foundBin = false;
    bool foundLin = false;

    auto start = steady_clock::now();
    for (int i = 0; i < RUNS; i++) {
        foundBin = binarySearch(sortedArr, target);
    }
    auto end = steady_clock::now();
    double avgBin = duration_cast<nanoseconds>(end - start).count() / static_cast<double>(RUNS);



    start = steady_clock::now();
    for (int i = 0; i < RUNS; i++) {
        foundLin = linearSearch(sortedArr, target);
    }
    end = steady_clock::now();
    double avgLin = duration_cast<nanoseconds>(end - start).count() / static_cast<double>(RUNS);



    cout << "Результат: " << (foundBin ? "найдено" : "не найдено") << "\n";
    cout << "Бинарный поиск (среднее за " << RUNS << " прогонов): " << avgBin << " нс\n";
    cout << "Линейный поиск (среднее за " << RUNS << " прогонов): " << avgLin << " нс\n";
}




// обмен элементов
void swapElements(int arr[N]) {
    int i, j;
    cout << "Введите два индекса (от 0 до " << N - 1 << "): ";
    cin >> i >> j;

    if (i < 0 || i >= N || j < 0 || j >= N) {
        cout << "Ошибка: индексы вне диапазона!\n";
        return;
    }

    const int ITERATIONS = 100000;
    int temp[N];
    copyArray(arr, temp);

    auto start = steady_clock::now();
    for (int k = 0; k < ITERATIONS; k++) {
        swap(temp[i], temp[j]);
    }
    auto end = steady_clock::now();
    double avgTime = duration_cast<nanoseconds>(end - start).count() / static_cast<double>(ITERATIONS);

    swap(arr[i], arr[j]);
    cout << "Элементы на позициях " << i << " и " << j << " поменяны местами.\n";
    cout << "Среднее время одного обмена: " << avgTime << " нс\n";
}




// задание 9
void individualTask9(const int original[N]) {
    int result[N];
    copyArray(original, result);
    int replacedCount = 0;

    for (int i = 0; i < N; i++) {
        if (result[i] % 3 == 0) {
            result[i] = 0;
            replacedCount++;
        }
    }

    cout << "Массив после замены элементов, кратных 3, на нули:\n";
    printArray(result);
    cout << "Количество произведённых замен: " << replacedCount << "\n";
}






int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int original[N];
    int sortedArr[N];
    fillArrayRandom(original);
    copyArray(original, sortedArr);
    quickSort(sortedArr, 0, N - 1);

    int choice = -1;
    while (choice != 0) {
        cout << "\n========== МЕНЮ ==========\n"
             << "1. Сгенерировать случайный массив (-99..99) и вывести\n"
             << "2. Ввести массив вручную\n"
             << "3. Отсортировать массив (5 сортировок) и замерить время\n"
             << "4. Поиск min и max (неотсорт. vs отсорт.)\n"
             << "5. Среднее min/max и поиск совпадений\n"
             << "6. Количество элементов меньше a (в отсортированном)\n"
             << "7. Количество элементов больше b (в отсортированном)\n"
             << "8. Бинарный поиск vs обычный перебор\n"
             << "9. Обмен двух элементов по индексам\n"
             << "10. Индивидуальное задание (№9: кратные 3 -> 0)\n"
             << "0. Выход\n"
             << "Выберите пункт: ";
        cin >> choice;
        cout << "\n";

        switch (choice) {
            case 1:
                fillArrayRandom(original);
                copyArray(original, sortedArr);
                quickSort(sortedArr, 0, N - 1);
                cout << "Новый случайный массив:\n";
                printArray(original);
                break;
            case 2:
                fillArrayManual(original);
                copyArray(original, sortedArr);
                quickSort(sortedArr, 0, N - 1);
                cout << "Введённый массив:\n";
                printArray(original);
                break;
            case 3:
                runSorts(original, sortedArr);
                break;
            case 4:
                findMinMax(original, sortedArr);
                break;
            case 5:
                findAverageMatches(original, sortedArr);
                break;
            case 6:
                countLessThanA(sortedArr);
                break;
            case 7:
                countGreaterThanB(sortedArr);
                break;
            case 8:
                compareSearches(sortedArr);
                break;
            case 9:
                swapElements(original);
                copyArray(original, sortedArr);
                quickSort(sortedArr, 0, N - 1);
                break;
            case 10:
                individualTask9(original);
                break;
            case 0:
                cout << "Выход из программы.\n";
                break;
            default:
                cout << "Неверный пункт меню.\n";
        }
    }

    return 0;
}