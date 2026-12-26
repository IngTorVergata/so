#define VALUE 10 // known only inside this file

int function_a(int x);

int function_a(int x) {
    return x % VALUE;
}
