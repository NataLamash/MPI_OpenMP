#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include <omp.h>

using namespace std;

vector<int> generateHardArray(int n) {
    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        a[i] = n - i;
    }

    return a;
}

void writeArrayToFile(const vector<int>& a, const string& filename) {
    ofstream file(filename);

    file << a.size() << endl;

    for (int i = 0; i < a.size(); i++) {
        file << a[i] << " ";
    }

    file.close();
}

void oddEvenSortOpenMP(vector<int>& a) {
    int n = a.size();

    for (int phase = 0; phase < n; phase++) {
        int start = phase % 2;

#pragma omp parallel for schedule(static)
        for (int i = start; i < n - 1; i += 2) {
            if (a[i] > a[i + 1]) {
                swap(a[i], a[i + 1]);
            }
        }
    }
}

int main() {
    int n;
    int threads;

    cout << "Enter array size: ";
    cin >> n;

    cout << "Enter number of threads: ";
    cin >> threads;

    omp_set_num_threads(threads);

    vector<int> a = generateHardArray(n);

    writeArrayToFile(a, "input.txt");

    double start = omp_get_wtime();

    oddEvenSortOpenMP(a);

    double end = omp_get_wtime();

    writeArrayToFile(a, "output.txt");

    cout << endl;
    cout << "OpenMP Odd-Even Sort" << endl;
    cout << "Array size: " << n << endl;
    cout << "Threads: " << threads << endl;
    cout << "Time: " << end - start << " seconds" << endl;
    cout << "Sorted: " << boolalpha << is_sorted(a.begin(), a.end()) << endl;
    cout << "Input file: input.txt" << endl;
    cout << "Output file: output.txt" << endl;

    return 0;
}