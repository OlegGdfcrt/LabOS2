#include <iostream>
#include <windows.h>
#include <vector>
#include <clocale>

using namespace std;

struct ThreadData {
    vector<int>* array;
    int* minValue;
    int* maxValue;
    double* averageValue;
};

DWORD WINAPI min_max_thread(LPVOID lpParam) {
    ThreadData* data = (ThreadData*)lpParam;
    vector<int>& arr = *(data->array);

    if (arr.empty()) {
        return 0;
    }

    int min_val = arr[0];
    int max_val = arr[0];

    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
        Sleep(7);
    }

    *(data->minValue) = min_val;
    *(data->maxValue) = max_val;

    cout << "min_max thread: Minimum element = " << min_val
        << ", Maximum element = " << max_val << endl;

    return 0;
}

DWORD WINAPI average_thread(LPVOID lpParam) {
    ThreadData* data = (ThreadData*)lpParam;
    vector<int>& arr = *(data->array);

    if (arr.empty()) {
        *(data->averageValue) = 0.0;
        return 0;
    }

    double sum = 0;
    for (size_t i = 0; i < arr.size(); i++) {
        sum += arr[i];
        Sleep(12);
    }

    double average = sum / arr.size();
    *(data->averageValue) = average;

    cout << "average thread: Average value = " << average << endl;

    return 0;
}

int main() {
    setlocale(LC_ALL, "Russian");

    vector<int> numbers;
    int n;

    cout << "Введите размер массива: ";
    cin >> n;

    if (n <= 0) {
        cout << "Размер массива должен быть положительным числом!" << endl;
        return 1;
    }

    numbers.resize(n);
    cout << "Введите " << n << " элементов массива:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> numbers[i];
    }

    cout << "\nИсходный массив: ";
    for (int num : numbers) {
        cout << num << " ";
    }
    cout << endl;

    int minValue = 0;
    int maxValue = 0;
    double averageValue = 0.0;

    ThreadData threadData;
    threadData.array = &numbers;
    threadData.minValue = &minValue;
    threadData.maxValue = &maxValue;
    threadData.averageValue = &averageValue;

    HANDLE hMinMax = CreateThread(NULL, 0, min_max_thread, &threadData, 0, NULL);
    HANDLE hAverage = CreateThread(NULL, 0, average_thread, &threadData, 0, NULL);

    if (hMinMax == NULL || hAverage == NULL) {
        cout << "Ошибка при создании потоков!" << endl;
        return 1;
    }

    cout << "\nОжидание завершения потоков..." << endl;
    WaitForSingleObject(hMinMax, INFINITE);
    WaitForSingleObject(hAverage, INFINITE);

    CloseHandle(hMinMax);
    CloseHandle(hAverage);

    cout << "\nЗамена минимального и максимального элементов на среднее значение..." << endl;

    for (int& num : numbers) {
        if (num == minValue || num == maxValue) {
            num = static_cast<int>(averageValue);
        }
    }

    cout << "Модифицированный массив: ";
    for (int num : numbers) {
        cout << num << " ";
    }
    cout << endl;

    cout << "\nРабота программы завершена." << endl;

    return 0;
}