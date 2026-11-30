// Three callable forms with RAII-managed lifetimes and synchronized output.
#include <iostream>
#include <string_view>
#include <syncstream>
#include <thread>

void report(std::string_view label) {
    std::osyncstream(std::cout) << label << '\n';
}

struct Reporter {
    void operator()() const { report("object"); }
};

int main() {
    {
        std::jthread function(report, "function");
        std::jthread object{Reporter{}};
        std::jthread lambda([] { report("lambda"); });
    }  // Each jthread joins before the enclosing scope continues.
    std::cout << "All workers complete\n";
}
