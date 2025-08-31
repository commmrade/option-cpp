#include "optional.hpp"
#include <print>
#include <optional>

struct Ass {
    int i;
    Ass(int i) : i(i) {
        std::println("Constructor");
    }

    ~Ass() {
        std::println("Destructor");
    }
};

int main() {
    

    option<std::string> two{"two"};
    {
        option<std::string> opt{};
        opt = "aaaa";
        two = std::move(opt);

        std::println("{} {}", std::as_const(two).value(), 1);
    }
    
    

    return 0;
}