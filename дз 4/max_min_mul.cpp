#include <vector>

int MinMaxMul(std::vector<int> data) {
    int data_sz = data.size();
    if (data_sz < 3)
        return -1;

    int min_idx = 1;
    int max_idx = 2;

    while (true) {
        int new_min_idx = min_idx * 2 + 1;
        if (new_min_idx >= data_sz)
            break;

        min_idx = new_min_idx;
    }

    while (true) {
        int new_max_idx = max_idx * 2 + 2;
        if (new_max_idx >= data_sz)
            break;

        max_idx = new_max_idx;
    }

    return data[min_idx] * data[max_idx];
}
