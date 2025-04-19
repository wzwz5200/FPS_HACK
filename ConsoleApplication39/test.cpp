#include "test.h"

#include <chrono>
#include <iostream>
void TEST(int pid)
{

    DWORD64 address = 0x7ff7ab26d1c0;

    const int size = 1000000 * sizeof(int); // 4MB
    BYTE* buffer = new BYTE[size];

    auto start = std::chrono::high_resolution_clock::now();

    BOOL success = ZfDriver::ReadBytes(pid, address, size, buffer);

    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();

    if (success) {
        std::cout << "[✔] 驱动成功读取 " << size / 1024 << " KB 数据，用时 " << ms << " 毫秒。" << std::endl;

        int* intBuffer = reinterpret_cast<int*>(buffer);

        // 输出前10个数据
        std::cout << "前10个数据: ";
        for (int i = 0; i < 10; ++i) {
            std::cout << intBuffer[i] << " ";
        }
        std::cout << std::endl;

        // 输出最后10个数据
        std::cout << "最后10个数据: ";
        for (int i = 1000000 - 10; i < 1000000; ++i) {
            std::cout << intBuffer[i] << " ";
        }
        std::cout << std::endl;

        // 简单校验
        if (intBuffer[0] == 0 && intBuffer[1] == 1 && intBuffer[999999] == 999999)
            std::cout << "[✔] 数据验证通过" << std::endl;
        else
            std::cout << "[✘] 数据异常" << std::endl;

    }
    else {
        std::cout << "[✘] 驱动读取失败" << std::endl;
    }


    delete[] buffer;
  


}
