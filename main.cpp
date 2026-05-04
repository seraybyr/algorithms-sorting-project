#include <bits/stdc++.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <fstream>
using namespace std;

// ---------------- SORTING ALGORITHMS ----------------

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
        }
    }
}

void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for(int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void mergeVec(vector<int>& arr, int l, int m, int r) {
    vector<int> left(arr.begin() + l, arr.begin() + m + 1);
    vector<int> right(arr.begin() + m + 1, arr.begin() + r + 1);

    int i = 0, j = 0, k = l;

    while(i < left.size() && j < right.size()) {
        if(left[i] <= right[j]) arr[k++] = left[i++];
        else arr[k++] = right[j++];
    }

    while(i < left.size()) arr[k++] = left[i++];
    while(j < right.size()) arr[k++] = right[j++];
}

void mergeSort(vector<int>& arr, int l, int r) {
    if(l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        mergeVec(arr, l, m, r);
    }
}

int partitionQS(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for(int j = low; j < high; j++) {
        if(arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if(low < high) {
        int pi = partitionQS(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if(l < n && arr[l] > arr[largest]) largest = l;
    if(r < n && arr[r] > arr[largest]) largest = r;

    if(largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    for(int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for(int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// Safe Counting Sort
void countingSort(vector<int>& arr) {
    int maxVal = *max_element(arr.begin(), arr.end());
    vector<int> count(maxVal + 1, 0);

    for(int x : arr) count[x]++;

    int index = 0;
    for(int i = 0; i <= maxVal; i++) {
        while(count[i]--) arr[index++] = i;
    }
}

// ---------------- DATA ----------------

vector<int> generateRandom(int n) {
    vector<int> arr(n);
    for(int i = 0; i < n; i++) {
        arr[i] = rand() % 100000;
    }
    return arr;
}

// ---------------- HARD TIMEOUT ----------------

template <typename Func>
void runSort(const string& name, Func sortFunc, const vector<int>& original, int size, ofstream& file) {

    pid_t pid = fork();

    if(pid == 0) {
        // child process
        vector<int> arr = original;

        auto start = chrono::high_resolution_clock::now();
        sortFunc(arr);
        auto end = chrono::high_resolution_clock::now();

        double t = chrono::duration<double>(end - start).count();
        cout << name << "," << size << "," << t << endl;

        _exit(0);
    }
    else {
        int status = 0;
        int elapsed = 0;

        while(elapsed < 100) {
            pid_t result = waitpid(pid, &status, WNOHANG);
            if(result == pid) {
                // finished normally
                file << name << "," << size << ",OK\n";
                return;
            }
            sleep(1);
            elapsed++;
        }

        // timeout → kill process
        kill(pid, SIGKILL);
        waitpid(pid, &status, 0);

        cout << name << "," << size << ",TIMEOUT" << endl;
        file << name << "," << size << ",TIMEOUT\n";
    }
}

// ---------------- MAIN ----------------

int main() {
    srand(time(0));

    ofstream file("results.csv");
    file << "Algorithm,Size,Result\n";

    vector<int> sizes = {100, 10000, 1000000};

    for(int size : sizes) {

        vector<int> data = generateRandom(size);

        runSort("Bubble", bubbleSort, data, size, file);
        runSort("Insertion", insertionSort, data, size, file);
        runSort("Heap", heapSort, data, size, file);

        runSort("Merge", [&](vector<int>& a) {
            mergeSort(a, 0, a.size() - 1);
        }, data, size, file);

        runSort("Quick", [&](vector<int>& a) {
            quickSort(a, 0, a.size() - 1);
        }, data, size, file);

        runSort("Counting", countingSort, data, size, file);

        cout << "---------------------" << endl;
    }

    file.close();
    return 0;
}