#include <iostream>
#include <cstdio>

using namespace std;

template<bool IsMin>
struct Heap {
    int* arr;
    int cnt;
    int capacity;
    Heap() {
        capacity = 500005;
        arr = new int[capacity];
        cnt = 0;
    }
    ~Heap() { delete[] arr; }
    bool comp(int a, int b) {
        return IsMin ? a < b : a > b;
    }
    void push(int x) {
        if (cnt + 1 >= capacity) {
            capacity *= 2;
            int* new_arr = new int[capacity];
            for (int i = 1; i <= cnt; ++i) new_arr[i] = arr[i];
            delete[] arr;
            arr = new_arr;
        }
        arr[++cnt] = x;
        for (int i = cnt, j = cnt >> 1; j; i = j, j >>= 1) {
            if (comp(arr[i], arr[j])) {
                int tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
            } else break;
        }
    }
    void pop() {
        if (!cnt) return;
        arr[1] = arr[cnt--];
        int i = 1;
        while ((i << 1) <= cnt) {
            int j = i << 1;
            if (j + 1 <= cnt && comp(arr[j + 1], arr[j])) j++;
            if (comp(arr[j], arr[i])) {
                int tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
                i = j;
            } else break;
        }
    }
    int top() { return arr[1]; }
    bool empty() { return cnt == 0; }
};

Heap<true> up_reqs, up_del;
Heap<false> down_reqs, down_del;

void clean_up() {
    while (!up_reqs.empty() && !up_del.empty() && up_reqs.top() == up_del.top()) {
        up_reqs.pop();
        up_del.pop();
    }
}

void clean_down() {
    while (!down_reqs.empty() && !down_del.empty() && down_reqs.top() == down_del.top()) {
        down_reqs.pop();
        down_del.pop();
    }
}

bool str_eq(const char* a, const char* b) {
    while (*a && *b) {
        if (*a != *b) return false;
        a++; b++;
    }
    return *a == *b;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    if (!(cin >> n)) return 0;
    
    int curr = 0;
    int dir = 1;
    
    for (int i = 0; i < n; ++i) {
        char op[10];
        cin >> op;
        if (str_eq(op, "add")) {
            int x;
            cin >> x;
            if (x > curr) up_reqs.push(x);
            else if (x < curr) down_reqs.push(x);
        } else if (str_eq(op, "cancel")) {
            int x;
            cin >> x;
            if (x > curr) up_del.push(x);
            else if (x < curr) down_del.push(x);
        } else if (str_eq(op, "action")) {
            clean_up();
            clean_down();
            if (up_reqs.empty() && down_reqs.empty()) continue;
            
            if (dir == 1) {
                if (!up_reqs.empty()) {
                    curr = up_reqs.top();
                    up_reqs.pop();
                } else {
                    dir = -1;
                    curr = down_reqs.top();
                    down_reqs.pop();
                }
            } else {
                if (!down_reqs.empty()) {
                    curr = down_reqs.top();
                    down_reqs.pop();
                } else {
                    dir = 1;
                    curr = up_reqs.top();
                    up_reqs.pop();
                }
            }
        } else if (str_eq(op, "locate")) {
            cout << curr << "\n";
        }
    }
    return 0;
}
