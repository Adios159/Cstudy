#include "fun.cpp"

int main() {
    Fun<int> Fun1(23);
    Fun<double> Fun2(12.3);
    Fun<char> Fun3('A');

    cout << Fun1.get() << ' ' << Fun2.get() << ' ' << Fun3.get() << endl;
    return 0;
}