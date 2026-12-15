#include "integer.h"

int main() {
    for(int i = 0; i < 100000000; i++) {
        try {
            Integer integer(i);
            cout << integer.getValue() << "\n";
        }
        catch(...) {
            cout << "Exception happend\n";
        }
    }
    return 0;
}