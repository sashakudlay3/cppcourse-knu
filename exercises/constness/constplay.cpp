#include <iostream>
#include <string>

/* This is a dummy function to demonstrate pass by value.
 * Since it doesn't do anything with the argument, we suppress
 * possible compiler warnings using `maybe_unused`.
 */
void copy(int a) {
    [[maybe_unused]] int val = a;
}

void copyConst(const int a) {
    [[maybe_unused]] int val = a;
}

void write(int* a) {
    *a = 42;
}
void write(int& a) {
    a = 42;
}

void read(const int* a) {
    [[maybe_unused]] int val = *a;
}
void read(int const & a) {
    // [[maybe_unused]] int val = a = 2; Помилка: посилання на константне значення 
}

struct Test {
    void hello(std::string &s) {
        std::cout << "Hello " << s << '\n';
    }
    void helloConst(std::string &s) const {
        std::cout << "Hello " << s << '\n';
    }
};

int main() {
    // try pointer to constant
    int a = 1, b = 2;
    int const *i = &a;
     // *i = 5; // Помилка: не можна змінювати значення через вказівник на константу
    i = &b;

    // try constant pointer
    int * const j = &a;
    *j = 5;
   // j = &b; // Помилка: j — це константний вказівник, не можна переназначити

    // try constant pointer to constant
    int const * const k = &a;
    // *k = 5; // Помилка: не можна змінити значення через вказівник на константу
    // k = &b; // Помилка: не можна переназначити адресу

    // try constant arguments of functions
    int l = 0;
    const int m = 0;
    copy(l);
    copy(m);
    copyConst(l);
    copyConst(m);

    // try constant arguments of functions with pointers
    {
      int *p = &a;
      const int *r = &b;
      write(p);
       // write(r);  // Помилка: неможливо передати const int* у write(int*) — write може змінити значення
      read(p);
      read(r);
    }

    // try constant arguments of functions with references
    {
      int p = 0;
      const int r = 0;
      // write(2);  //  Помилка: не можна взяти посилання на літерал (немає змінної, щоб отримати reference)
        // write(r);  //  Помилка: write(int&) очікує немодифікований аргумент, а r — const
        // read(2);   //  Помилка: read(int const &) має reference, але літерал не можна змінити через = 2
      read(r);
    }

    // try constant method in a class
    Test t;
    const Test tc;
    std::string s("World");
    t.hello(s);
     // tc.hello(s);    // Помилка: метод hello не є константним, а об'єкт tc є const
    t.helloConst(s);
    tc.helloConst(s);

    return 0;
}
