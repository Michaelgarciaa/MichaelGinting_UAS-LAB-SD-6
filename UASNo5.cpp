#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int interpolationSearch(vector<int>& arr, int x) {
    int low = 0, high = arr.size() - 1;

    while (low <= high && x >= arr[low] && x <= arr[high]) {
        if (low == high) {
            return (arr[low] == x) ? low : -1;
        }

        int mid = low + ((x - arr[low]) * (high - low)) / (arr[high] - arr[low]);

        if (arr[mid] == x) return mid;
        if (arr[mid] < x) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int main() {
    int n, key;
    cin >> n;

    vector<int> seats(n);
    for (int i = 0; i < n; i++) cin >> seats[i];

    cin >> key;

    int index = interpolationSearch(seats, key);

    cout << "Mencari Kursi No: " << key << endl;

    if (index != -1) {
        cout << "Status: TERSEDIA" << endl;
        cout << "Detail: Ditemukan pada index [" << index << "]" << endl;
    } else {
        cout << "Status: TIDAK TERSEDIA" << endl;
        int closest = -1;
        for (int i = 0; i < n; i++) {
            if (seats[i] > key) { closest = seats[i]; break; }
        }
        cout << "Opsi: Kursi terdekat yang tersedia adalah No. " << closest << endl;
    }

    return 0;
}


