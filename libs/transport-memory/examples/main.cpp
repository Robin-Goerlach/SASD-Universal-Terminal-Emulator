// SPDX-License-Identifier: MIT
#include <sasd/transport/memory.hpp>
int main() {
    sasd::transport::Memory memory;
    unsigned char byte = 42, received = 0;
    using sasd::transport::Error;
    return memory.open() == Error::none && memory.inject({&byte, 1}).count == 1 &&
        memory.read({&received, 1}).count == 1 && received == byte &&
        memory.close() == Error::none ? 0 : 1;
}
