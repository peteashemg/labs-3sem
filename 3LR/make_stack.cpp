#include <fstream>
#include "stack.hpp"

int main() {
    lab3::Stack st{1, 2, 3};
    std::ofstream f("stack.bin", std::ios::binary);
    st.write_binary(f);
}
