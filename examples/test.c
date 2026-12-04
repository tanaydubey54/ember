int add(int a, int b) {
    return a + b;
}

int main() {
    int x = 10;
    int total = 0;
    while (x > 0) {
        total = add(total, x * 2);
        x = x - 1;
    }
    if (total >= 100) {
        return 1;
    } else {
        return 0;
    }
}
