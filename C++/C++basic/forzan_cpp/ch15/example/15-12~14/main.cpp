#include "stack.cpp"

int main() {
    Stack<int> stack(10);
    for(int i = 0; i < 5; i++) {
        stack.push(i);
    }

    cout << stack.pop() << ' ' << stack.pop() << endl;
    return 0;
} 