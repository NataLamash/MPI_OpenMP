#include <mpi.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include <cstdlib>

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

void oddEvenSort(vector<int>& a) {
    int n = a.size();

    for (int phase = 0; phase < n; phase++) {
        int start = phase % 2;

        for (int i = start; i + 1 < n; i += 2) {
            if (a[i] > a[i + 1]) {
                swap(a[i], a[i + 1]);
            }
        }
    }
}

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n = 10000;

    if (argc > 1) {
        n = atoi(argv[1]);
    }

    vector<int> counts(size);
    vector<int> displs(size);

    int base = n / size;
    int remainder = n % size;

    for (int i = 0; i < size; i++) {
        counts[i] = base + (i < remainder ? 1 : 0);
    }

    displs[0] = 0;

    for (int i = 1; i < size; i++) {
        displs[i] = displs[i - 1] + counts[i - 1];
    }

    vector<int> data;

    if (rank == 0) {
        data = generateHardArray(n);
        writeArrayToFile(data, "input.txt");
    }

    vector<int> local(counts[rank]);

    MPI_Scatterv(
        rank == 0 ? data.data() : nullptr,
        counts.data(),
        displs.data(),
        MPI_INT,
        local.data(),
        counts[rank],
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    MPI_Barrier(MPI_COMM_WORLD);
    double start = MPI_Wtime();

    oddEvenSort(local);

    vector<int> result;

    if (rank == 0) {
        result.resize(n);
    }

    MPI_Gatherv(
        local.data(),
        counts[rank],
        MPI_INT,
        rank == 0 ? result.data() : nullptr,
        counts.data(),
        displs.data(),
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0) {
        oddEvenSort(result);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    double end = MPI_Wtime();

    if (rank == 0) {
        writeArrayToFile(result, "output.txt");

        cout << "MPI Odd-Even Sort" << endl;
        cout << "Array size: " << n << endl;
        cout << "Processes: " << size << endl;
        cout << "Time: " << end - start << " seconds" << endl;
        cout << "Sorted: " << boolalpha << is_sorted(result.begin(), result.end()) << endl;
        cout << "Input file: input.txt" << endl;
        cout << "Output file: output.txt" << endl;
    }

    MPI_Finalize();

    return 0;
}