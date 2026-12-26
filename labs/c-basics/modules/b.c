#define VALUE 12 // the same name, another file: no conflict

int function_b(int x);

int function_b(int x) {
    return x % VALUE;
}
