// Sample DSL Program 2 - Functions

func add(int a, int b) {
    int sum = a + b;
    return sum;
}

func factorial(int n) {
    int result = 1;
    int i = 1;
    while (i <= n) {
        result = result * i;
        i = i + 1;
    }
    return result;
}

int x = 5;
int y = 3;
int s = add(x, y);
print(s);

int fact = factorial(5);
print(fact);
